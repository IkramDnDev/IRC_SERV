#include "../includes/Utils.hpp"
#include "../includes/Server.hpp"
#include "../includes/Client.hpp"
#include "../includes/Message.hpp"


/*
syntax : QUIT :reason

1 -> Parse reason
2 -> build QUIT msg
3 -> Notify other users in same channel that the sender in. ex msg :
    with reason -> :alice!user@host QUIT :Quit: Bye
    without reason -> :alice!user@host QUIT :Quit:
4 -> Remove client from : members, invited list, operators list
5 -> remove the channel if there is no member in it
6 -> give the privelige of operator to the first member in the list if there no other ioperator
7 -> send ERROR to the quitting client ex: ERROR :Closing Link: Quit: Bye
8 -> remove client from server
9 -> close socket

*/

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

