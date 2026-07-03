#include "../includes/Utils.hpp"
#include "../includes/Server.hpp"
#include "../includes/Client.hpp"
#include "../includes/Channel.hpp"
#include "../includes/Message.hpp"
#include "../includes/IrcReply.hpp"


void handle_privmsg_request(Server &server, Client &client, Message &msg)
{
    const std::string nick = client.getNickname();

    if (msg.args.empty())
    {
        client.envoyerMessage(ERR_NORECIPIENT(nick, "PRIVMSG"));
        return;
    }

    std::string target = msg.args[0];

    if (msg.args.size() < 2)
    {
        client.envoyerMessage(ERR_NOTEXTTOSEND(nick));
        return;
    }

    std::string text = msg.args[1];
    for (size_t i = 2; i < msg.args.size(); ++i)
        text += " " + msg.args[i];

    if (!text.empty() && text[0] == ':')
        text.erase(0, 1);

    if (text.empty())
    {
        client.envoyerMessage(ERR_NOTEXTTOSEND(nick));
        return;
    }
    //hna addaptation bach    
    std::string fullMsg = client.ClientHostmask() + " PRIVMSG " + target + " :" + text + IRC_LINE_END;

    if (!target.empty() && (target[0] == '#' || target[0] == '&'))
    {
        std::map<std::string, Channel> &channels = server.getChannels();
        std::map<std::string, Channel>::iterator it = channels.find(target);
        if (it == channels.end())
        {
            client.envoyerMessage(ERR_NOSUCHCHANNEL(nick, target));
            return;
        }

        Channel &channel = it->second;

        if (!channel.isMember(&client))
        {
            client.envoyerMessage(ERR_CANNOTSENDTOCHAN(nick, target));
            return;
        }

        channel.broadcast(fullMsg, client.getSocket());
        return;
    }

    Client *targetClient = server.findClientByNickname(target);
    if (!targetClient)
    {
        client.envoyerMessage(ERR_NOSUCHNICK(nick, target));
        return;
    }
    // file transfer bonus
    if (text.find("\001DCC") == 0)
    {
        std::cout << "[DCC] Transfert de fichier détecté de " << nick << " vers " << target << std::endl;
    }
    targetClient->envoyerMessage(fullMsg);
}