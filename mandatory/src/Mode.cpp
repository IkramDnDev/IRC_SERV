#include "../includes/Utils.hpp"
#include "../includes/Server.hpp"
#include "../includes/Client.hpp"
#include "../includes/Channel.hpp"
#include "../includes/Message.hpp"
#include "../includes/IrcReply.hpp"
#include <cstdlib>  // std::atol
#include <climits>  // INT_MAX
#include <cctype>   // std::isdigit

static bool validKey(const std::string &key)
{
    if (key.empty())
        return false;

    for (size_t i = 0; i < key.size(); i++)
    {
        unsigned char c = static_cast<unsigned char>(key[i]);

        if (c == ' ' || c == ',' ||
            c == '\r' || c == '\n' ||
            !std::isprint(c))
            return false;
    }
    return true;
}

static bool applyMode(Server &server, Client &client, Channel &channel,
                       char modeChar, bool adding, const std::string &param,
                       bool &paramConsumed, std::string &outParam)
{
    const std::string nick        = client.getNickname();
    const std::string channelName = channel.getName();
    bool changed = false;

    switch (modeChar)
    {
        case 'i':
            paramConsumed = false;
            if (channel.isInviteOnly() != adding) {
                channel.setInviteOnly(adding);
                changed = true;
            }
            break;

        case 't':
            paramConsumed = false;
            if (channel.isTopicRestricted() != adding) {
                channel.setTopicRestricted(adding);
                changed = true;
            }
            break;

        case 'k':
            paramConsumed = true; 
            if (adding) {
                if (!channel.getKey().empty()) {
                    // ERR_KEYSET (467)
                    client.envoyerMessage(":" + IRC_SERVER_PREFIX + " 467 " + nick + " " + channelName + " :Channel key already set\r\n");
                    return false;
                }
                if (!validKey(param)){
                    client.envoyerMessage(ERR_INVALIDMODEPARAM(nick, channelName));
                    return false;
                }
                channel.setKey(param);
                outParam = param;
                changed = true;
            } else {
                if (!channel.getKey().empty()) {
                    if (param == channel.getKey()) {
                        channel.removeKey();
                        outParam = param;
                        changed = true;
                    }
                }
            }
            break;

        case 'o':
            paramConsumed = true;
            if (!param.empty()) {
                Client *target = server.findClientByNickname(param);
                if (!target || !channel.isMember(target)) {
                    client.envoyerMessage(ERR_USERNOTINCHANNEL(nick, param, channelName));
                    return false;
                }
                if (adding && !channel.isOperator(target)) {
                    channel.addOperator(target);
                    outParam = param;
                    changed = true;
                } else if (!adding && channel.isOperator(target)) {
                    channel.removeOperator(target);
                    outParam = param;
                    changed = true;
                }
            }
            break;

        case 'l':
            if (adding) {
                paramConsumed = true;
                if (!param.empty()) {
                    bool isNumeric = true;
                    for (size_t i = 0; i < param.length(); ++i) {
                        if (!std::isdigit(param[i])) {
                            isNumeric = false;
                            break;
                        }
                    }
                    
                    if (isNumeric) {
                        long limit = std::atol(param.c_str());
                        if (limit > 0 && limit <= INT_MAX) {
                            if (channel.getUserLimit() != static_cast<int>(limit)) {
                                channel.setUserLimit(static_cast<int>(limit));
                                outParam = param;
                                changed = true;
                            }
                        }
                    }
                }
            } else {
                paramConsumed = false;
                if (channel.getUserLimit() > 0) { 
                    channel.removeUserLimit();
                    changed = true;
                }
            }
            break;

        default:
            client.envoyerMessage(ERR_UNKNOWNMODE(nick, std::string(1, modeChar)));
            paramConsumed = false;
            return false;
    }
    
    return changed;
}

void handle_mode_request(Server &server, Client &client, Message &msg)
{
    const std::string nick = client.getNickname();

    if (msg.args.empty()) {
        client.envoyerMessage(ERR_NEEDMOREPARAMS(nick, "MODE"));
        return;
    }

    std::string channelName = msg.args[0];

    std::map<std::string, Channel> &channels = server.getChannels();
    std::map<std::string, Channel>::iterator it = channels.find(channelName);
    if (it == channels.end()) {
        client.envoyerMessage(ERR_NOSUCHCHANNEL(nick, channelName));
        return;
    }

    Channel &channel = it->second;

    if (!channel.isMember(&client)) {
        client.envoyerMessage(ERR_NOTONCHANNEL(nick, channelName));
        return;
    }

    if (msg.args.size() == 1) {
        std::string modes = channel.getModeString();
        if (modes.empty())
            client.envoyerMessage(":" + IRC_SERVER_PREFIX + " 324 " + nick + " " + channelName + IRC_LINE_END);
        else
            client.envoyerMessage(RPL_CHANNELMODEIS(nick, channelName, modes));
        return;
    }

    if (!channel.isOperator(&client)) {
        client.envoyerMessage(ERR_CHANOPRIVSNEEDED(nick, channelName));
        return;
    }

    std::string modeStr = msg.args[1];

    if (modeStr.empty() || (modeStr[0] != '+' && modeStr[0] != '-')) {
        return;
    }

    std::vector<std::string> params;
    for (size_t i = 2; i < msg.args.size(); ++i) {
        params.push_back(msg.args[i]);
    }

    std::string finalModes = "";
    std::string finalParams = "";
    bool adding = true;
    bool firstSign = true;
    bool currentSignAdding = true;
    size_t paramIndex = 0;
    
    // Protecter en repeter (+,-) ABNF
    bool signAllowed = true; 

    for (size_t i = 0; i < modeStr.size(); ++i) {
        char c = modeStr[i];
        
        if (c == '+' || c == '-') {
            if (!signAllowed) {
                return;
            }
            adding = (c == '+');
            signAllowed = false;
            continue;
        }

        signAllowed = true; 

        bool paramConsumed = false;
        std::string currentParam = "";
        std::string outParam = "";

        // les modes need paramètre
        bool needsParam = (c == 'o' || c == 'k' || (c == 'l' && adding));

        if (needsParam) {
            if (paramIndex < params.size()) {
                currentParam = params[paramIndex];
            } else {
                continue; 
            }
        }

        bool changed = applyMode(server, client, channel, c, adding, currentParam, paramConsumed, outParam);

        if (paramConsumed) {
            ++paramIndex;
        }

        // Construct RPL 
        if (changed) {
            if (firstSign || currentSignAdding != adding) {
                finalModes += (adding ? "+" : "-");
                currentSignAdding = adding;
                firstSign = false;
            }
            finalModes += c;

            if (!outParam.empty()) {
                finalParams += " " + outParam;
            }
        }
    }

    // RPL
    if (!finalModes.empty()) {
        std::string fullModeMsg = client.ClientHostmask() + " MODE " + channelName
                                + " " + finalModes + finalParams + IRC_LINE_END;
        client.envoyerMessage(fullModeMsg);
        channel.broadcast(fullModeMsg, client.getSocket());
    }
}
