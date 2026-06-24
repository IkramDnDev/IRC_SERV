#include "../includes/Utils.hpp"
#include "../includes/Server.hpp"
#include "../includes/Client.hpp"
#include "../includes/Channel.hpp"
#include "../includes/Message.hpp"
#include "../includes/IrcReply.hpp"

/*
**  TOPIC <channel> [:<topic>]
**
**  - Sans 2eme parametre -> affiche le topic actuel (ou RPL_NOTOPIC)
**  - Avec 2eme parametre -> change le topic (si le client a le droit)
*/
void handle_topic_request(Server &server, Client &client, Message &msg)
{
    const std::string nick = client.getNickname();

    // 1. Verifier qu'on a au moins le nom du channel
    if (msg.args.empty())
    {
        client.envoyerMessage(ERR_NEEDMOREPARAMS(nick, "TOPIC"));
        return;
    }

    std::string channelName = msg.args[0];

    // 2. Verifier que le channel existe
    std::map<std::string, Channel> &channels = server.getChannels();
    std::map<std::string, Channel>::iterator it = channels.find(channelName);
    if (it == channels.end())
    {
        client.envoyerMessage(ERR_NOSUCHCHANNEL(nick, channelName));
        return;
    }

    Channel &channel = it->second;

    // 3. Verifier que le client est membre du channel
    if (!channel.isMember(&client))
    {
        client.envoyerMessage(ERR_NOTONCHANNEL(nick, channelName));
        return;
    }

    // ---- Cas 1 : "TOPIC #channel" -> consulter le topic ----
    if (msg.args.size() == 1)
    {
        std::string topic = channel.getTopic();
        if (topic.empty())
            client.envoyerMessage(RPL_NOTOPIC(nick, channelName));
        else
            client.envoyerMessage(RPL_TOPIC(nick, channelName, topic));
        return;
    }

    // ---- Cas 2 : "TOPIC #channel :nouveau topic" -> changer le topic ----

    // Si mode +t actif, seul un operator peut changer le topic
    if (channel.isTopicRestricted() && !channel.isOperator(&client))
    {
        client.envoyerMessage(ERR_CHANOPRIVSNEEDED(nick, channelName));
        return;
    }

    // Reconstruire le topic complet (args[1] + args[2] + ... separes par espace)
    // car parse_message.cpp split sur les espaces et perd le ':'
    std::string newTopic = msg.args[1];
    for (size_t i = 2; i < msg.args.size(); ++i)
        newTopic += " " + msg.args[i];

    // Enlever le ':' de tete si present (convention IRC pour trailing param)
    if (!newTopic.empty() && newTopic[0] == ':')
        newTopic.erase(0, 1);

    channel.setTopic(newTopic);

    // Notifier l'auteur + tous les autres membres du channel
    std::string notif = client.ClientHostmask() + " TOPIC " + channelName + " :" + newTopic + IRC_LINE_END;
    client.envoyerMessage(notif);                      // message a l'auteur
    channel.broadcast(notif, client.getSocket());      // message a tous les autres membres (exclut l'auteur)
}