#include "../includes/Utils.hpp"
#include "../includes/Server.hpp"
#include "../includes/Client.hpp"
#include "../includes/Message.hpp"

/*
syntax : PART #channel1,channel2 <reason>

1 -> Authentified and enouph params
2 -> channel exist . if no pas to the following channel
3 -> client on channel
4 -> build part message ex:
    => if there is a reason ->  :alice!alice@127.0.0.1 PART #general :Bye everyone
    => No reason  -> :alice!alice@127.0.0.1 PART #general
5 -> broadcast the message to all cliente
8 -> remove user from : member list, operator list, invited list
9 -> remove the channel if there is no member in it
10 -> give the priveleg of operator to the first member in the list if there no other ioperator
*/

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

