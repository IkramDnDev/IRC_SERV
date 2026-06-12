#ifndef CHANNEL_HPP
#define CHANNEL_HPP

#include "../includes/Utils.hpp"
#include "../includes/Client.hpp"

class Channel
{
    private :

        std::string                 _nameChannel;
        std::vector<Client*>        _members;

    public :

        Channel();
        Channel(std::string name);
        ~Channel();

        std::string                 getName() const;
        void                        setName(std::string name);
        const std::vector<Client*>& getMembers() const;

        void                        addMember(Client* client);
        void                        removeMember(Client* client);
        bool                        isMember(Client* client);

        void                        broadcast(const std::string &message, int senderFd);
};

#endif