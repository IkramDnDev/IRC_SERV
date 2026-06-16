#ifndef                             CHANNEL_HPP
#define                             CHANNEL_HPP

#include                            "../includes/Utils.hpp"
#include                            "../includes/Client.hpp"

class Channel
{
    private :
    //1
        std::string                 _nameChannel;
        std::vector<Client*>        _members;

    public :
    //2
        Channel                     (std::string name);
        Channel                     ();
        ~Channel                    ();
    //3
        std::string                 getName() const;
        const std::vector<Client*>& getMembers() const;
        void                        setName(std::string name);
    //4
        void                        addMember(Client* client);
        void                        removeMember(Client* client);
        void                        broadcast(const std::string &message, int senderFd);
    //5
        bool                        isMember(Client* client);

};

#endif