#include "../includes/Utils.hpp"
#include "../includes/Server.hpp"
#include "../includes/Client.hpp"
#include "../includes/Message.hpp"

void    handle_part_request(Server &server, Client &client, Message &msg)
{
    if (!client.isAuthenticated())
    {
        client.envoyerMessage(ERR_NOTREGISTERED("*", "You have not registered - PASS/NICK/USER required first"));
        return;
    }

    if (msg.args.size() < 1)
    {
        client.envoyerMessage(ERR_NEEDMOREPARAMS(client.getNickname(), "PART"));
        return;
    }

    std::vector<std::string> channelList = split(msg.args[0]);

    for (size_t idx = 0; idx < channelList.size(); ++idx)
    {
        std::string channel_name = channelList[idx];
        
        // check if channel does not exist
        std::map<std::string, Channel> &channels = server.getChannels();
        std::map<std::string, Channel>::iterator it = channels.find(channel_name);
        if (it == channels.end())
        {
            client.envoyerMessage(ERR_NOSUCHCHANNEL(client.getNickname(), channel_name));
            continue;
        }
        Channel& ch = it->second;

        if (!ch.isMember(&client))
        {
            client.envoyerMessage(ERR_NOTONCHANNEL(client.getNickname(), channel_name));
            continue;
        }

        std::string reason = "";
        std::string partMsg = "";
        if (msg.args.size() >= 2)
        {       
            if (msg.args[1][0] == ':')
            {
                reason = msg.args[1].substr(1);
                for (size_t i = 2; i < msg.args.size(); i++)
                    reason += " " + msg.args[i];
            }
            else
                reason = msg.args[1];
            
            partMsg = make_prefix(client) + " PART " + channel_name + " :" + reason + IRC_LINE_END;    
        }
        else
            partMsg = make_prefix(client) + " PART " + channel_name + IRC_LINE_END;
           
        ch.broadcast(partMsg, client.getSocket());
        client.envoyerMessage(partMsg);

        bool wasOperator = ch.isOperator(&client);
        
        ch.removeMember(&client);
        
        if (ch.getMembers().empty())
        {
            server.getChannels().erase(channel_name);
            continue;
        }
        
        if (ch.isInvited(&client))
            ch.removeInvitedUser(&client);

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
        
    }
}

