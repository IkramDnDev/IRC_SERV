#include "../includes/Utils.hpp"
#include "../includes/Server.hpp"
#include "../includes/Client.hpp"
#include "../includes/Message.hpp"

void handle_join_request(Server &server, Client &client, Message &msg)
{
    if (msg.args.empty())
        return;

    std::string channel_name = msg.args[0];

    if (channel_name[0] != '#')
        channel_name = "#" + channel_name;

    Channel &channel = server.getChannels()[channel_name];

    channel.setName(channel_name);

    bool firstUser = channel.getMembers().empty();

    if (!channel.isMember(&client))
        channel.addMember(&client);

    if (firstUser)
        channel.addOperator(&client);

    std::string joinMsg =
        ":" + client.getNickname() + "!" +
        client.getUsername() + "@" +
        client.getHostName() +
        " JOIN :" + channel_name + "\r\n";

    channel.broadcast(joinMsg, client.getSocket());

    // NAMES reply
    std::string names;

    const std::vector<Client *> &members = channel.getMembers();

    for (size_t i = 0; i < members.size(); i++)
    {
        if (channel.isOperator(members[i]))
            names += "@";

        names += members[i]->getNickname();

        if (i + 1 < members.size())
            names += " ";
    }

    client.envoyerMessage(
        ":IRCServer 353 " +
        client.getNickname() +
        " = " + channel_name +
        " :" + names + "\r\n");

    client.envoyerMessage(
        ":IRCServer 366 " +
        client.getNickname() +
        " " + channel_name +
        " :End of /NAMES list\r\n");
}
