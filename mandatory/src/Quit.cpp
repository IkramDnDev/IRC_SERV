#include "../includes/Utils.hpp"
#include "../includes/Server.hpp"
#include "../includes/Client.hpp"
#include "../includes/Message.hpp"

void    handle_quit_request(Server &server, Client &client, Message &msg)
{
    std::string reason = "";
    if (msg.args.size() >= 1)
    {       
        if (msg.args[0][0] == ':')
        {
            reason = msg.args[0].substr(1);
            for (size_t i = 1; i < msg.args.size(); i++)
                reason += " " + msg.args[i];
        }
        else
            reason = msg.args[0];
    }
    std::string quitMsg = make_prefix(client) + " QUIT : Quit: " + reason + IRC_LINE_END;
    for (std::map<std::string, Channel>::iterator it = server.getChannels().begin(); it != server.getChannels().end();)
    {
        std::map<std::string, Channel>::iterator next = it;
        ++next;

        std::string channel_name = it->first;
        Channel& ch = it ->second;
        if (!ch.isMember(&client))
        {
            it = next;
            continue;
        }

        ch.broadcast(quitMsg, client.getSocket());
        
        bool wasOperator = ch.isOperator(&client);

        ch.removeMember(&client);
        
        if (ch.isInvited(&client))
            ch.removeInvitedUser(&client);
        
        if (ch.getMembers().empty())
        {
            server.getChannels().erase(channel_name);
            it = next;
            continue;
        }

        if (wasOperator)
        {
            if (!ch.getMembers().empty() && ch.getOperators().empty())
            {
                Client *newOp = *ch.getMembers().begin();
                ch.addOperator(newOp);
                std::string opMsg = IRC_SERVER_PREFIX + " MODE " + channel_name + " +o " + newOp->getNickname() + IRC_LINE_END;
                ch.broadcast(opMsg, client.getSocket());
            }
        }
        it = next;
    }
    std::string errorMsg = "ERROR :Closing Link: Quit: " + reason + IRC_LINE_END;
    client.envoyerMessage(errorMsg);

    int fd = client.getSocket();

    int index = server.findIndexClient(fd);
    server.disconnectClient(index);

    std::cout << " ● " << RED "[INFO] Client 👤 disconnected on fd " <<  RESET << fd << std::endl;
}

