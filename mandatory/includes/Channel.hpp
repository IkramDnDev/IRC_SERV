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

    //TOPIC
        std::string                 _topic;

    //MODE
        std::vector<Client*>        _operators;
        bool                        _inviteOnly;
        bool                        _topicRestricted;
        std::string                 _key;
        bool                        _hasKey;
        int                         _userLimit;
        bool                        _hasUserLimit;

        //part
        std::vector<Client*>        _invitedUsers;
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

    //TOPIC ---
        std::string                 getTopic() const;
        void                        setTopic(const std::string &topic);

    //MODE +o
        bool                        isOperator(Client* client);
        void                        addOperator(Client* client);
        void                        removeOperator(Client* client);

    //MODE +i
        bool                        isInviteOnly() const;
        void                        setInviteOnly(bool value);

    //MODE +t
        bool                        isTopicRestricted() const;
        void                        setTopicRestricted(bool value);

    //MODE +k
        bool                        hasKey() const;
        std::string                 getKey() const;
        void                        setKey(const std::string &key);
        void                        removeKey();

    //MODE +l
        bool                        hasUserLimit() const;
        int                         getUserLimit() const;
        void                        setUserLimit(int limit);
        void                        removeUserLimit();

    //string complet "+itk"
        std::string                 getModeString() const;


    //part

    void                        addInvitedUser(Client* client);
    void                        removeInvitedUser(Client* client);
    bool                        isInvited(Client* client) const;

    const std::vector<Client*>& getOperators() const;
    bool                        checkPassword(const std::string& pass) const;
    bool                        hasTopic() const;
};

#endif