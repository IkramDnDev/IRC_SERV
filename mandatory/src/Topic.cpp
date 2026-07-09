#include "../includes/Utils.hpp"
#include "../includes/Server.hpp"
#include "../includes/Client.hpp"
#include "../includes/Channel.hpp"
#include "../includes/Message.hpp"
#include "../includes/IrcReply.hpp"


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

    // ---- Cas 1 : Voir Topic ----
    if (msg.args.size() == 1)
    {
        std::string topic = channel.getTopic();
        if (topic.empty())
            client.envoyerMessage(RPL_NOTOPIC(nick, channelName));
        else
            client.envoyerMessage(RPL_TOPIC(nick, channelName, topic));
        return;
    }

    // ---- Cas 2 : Si mode +t actif, seul un operator peut changer le topic ----

    if (channel.isTopicRestricted() && !channel.isOperator(&client))
    {
        client.envoyerMessage(ERR_CHANOPRIVSNEEDED(nick, channelName));
        return;
    }

    // ---- Change a new Topic
    std::string newTopic = msg.args[1];

    if (!newTopic.empty() && newTopic[0] == ':'){
        for (size_t i = 2; i < msg.args.size(); ++i)
            newTopic += " " + msg.args[i];
        newTopic.erase(0, 1);
    }

    channel.setTopic(newTopic);

    // Notifier l'auteur + tous les autres membres du channel
    std::string notif = client.ClientHostmask() + " TOPIC " + channelName + " :" + newTopic + IRC_LINE_END;
    client.envoyerMessage(notif);
    channel.broadcast(notif, client.getSocket());
}
