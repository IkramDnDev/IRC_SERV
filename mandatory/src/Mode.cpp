#include "../includes/Utils.hpp"
#include "../includes/Server.hpp"
#include "../includes/Client.hpp"
#include "../includes/Channel.hpp"
#include "../includes/Message.hpp"
#include "../includes/IrcReply.hpp"

static void applyMode(Server &server, Client &client, Channel &channel,
                       char modeChar, bool adding, const std::string &param,
                       bool &paramUsed, std::string &appliedModes, std::string &appliedParams)
{
    const std::string nick        = client.getNickname();
    const std::string channelName = channel.getName();

    switch (modeChar)
    {
        case 'i':
            channel.setInviteOnly(adding);
            paramUsed = false;
            break;

        case 't':
            channel.setTopicRestricted(adding);
            paramUsed = false;
            break;

        case 'k':
            if (adding)
            {
                if (param.empty())
                {
                    // ✅ FIX 1 : error si pas de password
                    client.envoyerMessage(ERR_NEEDMOREPARAMS(nick, "MODE"));
                    paramUsed = false;
                    return;
                }
                channel.setKey(param);
                appliedParams += " " + param;
                paramUsed = true;
            }
            else
            {
                channel.removeKey();
                paramUsed = false;
            }
            break;

        case 'o':
        {
            if (param.empty())
            {
                client.envoyerMessage(ERR_NEEDMOREPARAMS(nick, "MODE"));
                paramUsed = false;
                return;
            }
            Client *target = server.findClientByNickname(param);
            if (!target || !channel.isMember(target))
            {
                client.envoyerMessage(ERR_USERNOTINCHANNEL(nick, param, channelName));
                paramUsed = true;
                return;
            }
            if (adding)
                channel.addOperator(target);
            else
                channel.removeOperator(target);
            appliedParams += " " + param;
            paramUsed = true;
            break;
        }

        case 'l':
            if (adding)
            {
                if (param.empty())
                {
                    client.envoyerMessage(ERR_NEEDMOREPARAMS(nick, "MODE"));
                    paramUsed = false;
                    return;
                }
                char *end;
                long limit = std::strtol(param.c_str(), &end, 10);
                if (*end != '\0' || limit <= 0 || limit > INT_MAX)
                {
                    paramUsed = true;
                    return;
                }
                channel.setUserLimit(static_cast<int>(limit));
                appliedParams += " " + param;
                paramUsed = true;
            }
            else
            {
                channel.removeUserLimit();
                paramUsed = false;
            }
            break;

        default:
            client.envoyerMessage(ERR_UNKNOWNMODE(nick, std::string(1, modeChar)));
            paramUsed = false;
            return; // ✅ مكيزيدش في appliedModes
    }

    // ✅ FIX 2 : sign كيتكتب مرة وحدة، letters كتتجمع
    // نشوفو واش sign lakhir f appliedModes = sign dial had mode
    char sign = adding ? '+' : '-';
    if (appliedModes.empty())
        appliedModes += sign;
    else
    {
        // واش آخر sign فـ appliedModes مختلف؟
        size_t lastSign = appliedModes.find_last_of("+-");
        bool currentAdding = (lastSign != std::string::npos && appliedModes[lastSign] == '+');
        if (currentAdding != adding)
            appliedModes += sign;
    }
    appliedModes += modeChar;
}

void handle_mode_request(Server &server, Client &client, Message &msg)
{
    const std::string nick = client.getNickname();

    if (msg.args.empty())
    {
        client.envoyerMessage(ERR_NEEDMOREPARAMS(nick, "MODE"));
        return;
    }

    std::string channelName = msg.args[0];

    std::map<std::string, Channel> &channels = server.getChannels();
    std::map<std::string, Channel>::iterator it = channels.find(channelName);
    if (it == channels.end())
    {
        client.envoyerMessage(ERR_NOSUCHCHANNEL(nick, channelName));
        return;
    }

    Channel &channel = it->second;

    if (!channel.isMember(&client))
    {
        client.envoyerMessage(ERR_NOTONCHANNEL(nick, channelName));
        return;
    }

    if (msg.args.size() == 1)
    {
        std::string modes = channel.getModeString();
        if (modes.empty())
            client.envoyerMessage(":" + IRC_SERVER_PREFIX + " 324 " + nick + " " + channelName + IRC_LINE_END);
        else
            client.envoyerMessage(RPL_CHANNELMODEIS(nick, channelName, modes));
        return;
    }

    if (!channel.isOperator(&client))
    {
        client.envoyerMessage(ERR_CHANOPRIVSNEEDED(nick, channelName));
        return;
    }

    std::string modeStr = msg.args[1];
    std::vector<std::string> params;
    for (size_t i = 2; i < msg.args.size(); ++i)
        params.push_back(msg.args[i]);

    size_t paramIndex  = 0;
    bool   adding      = true;
    std::string appliedModes;
    std::string appliedParams;

    for (size_t i = 0; i < modeStr.size(); ++i)
    {
        char c = modeStr[i];
        if (c == '+') { adding = true;  continue; }
        if (c == '-') { adding = false; continue; }

        std::string param;
        bool needsParam = (c == 'k') || (c == 'o') || (c == 'l' && adding);
        if (needsParam && paramIndex < params.size())
            param = params[paramIndex];

        bool paramUsed = false;
        applyMode(server, client, channel, c, adding, param, paramUsed, appliedModes, appliedParams);

        if (paramUsed)
            ++paramIndex;
    }

    if (!appliedModes.empty())
    {
        std::string fullModeMsg = client.ClientHostmask() + " MODE " + channelName
                                + " " + appliedModes + appliedParams + IRC_LINE_END;
        client.envoyerMessage(fullModeMsg);
        channel.broadcast(fullModeMsg, client.getSocket());
    }
} 