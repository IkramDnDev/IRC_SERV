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

    //--- AJOUTE pour TOPIC ---
        std::string                 _topic;

    //--- AJOUTE pour MODE ---
        std::vector<Client*>        _operators;       // mode +o
        bool                        _inviteOnly;       // mode +i
        bool                        _topicRestricted;  // mode +t
        std::string                 _key;              // mode +k
        bool                        _hasKey;
        int                         _userLimit;        // mode +l
        bool                        _hasUserLimit;

        // -> my part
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

    //--- AJOUTE : TOPIC ---
        std::string                 getTopic() const;
        void                        setTopic(const std::string &topic);

    //--- AJOUTE : MODE +o (operators) ---
        bool                        isOperator(Client* client);
        void                        addOperator(Client* client);
        void                        removeOperator(Client* client);

    //--- AJOUTE : MODE +i (invite-only) ---
        bool                        isInviteOnly() const;
        void                        setInviteOnly(bool value);

    //--- AJOUTE : MODE +t (topic restricted) ---
        bool                        isTopicRestricted() const;
        void                        setTopicRestricted(bool value);

    //--- AJOUTE : MODE +k (key) ---
        bool                        hasKey() const;
        std::string                 getKey() const;
        void                        setKey(const std::string &key);
        void                        removeKey();

    //--- AJOUTE : MODE +l (user limit) ---
        bool                        hasUserLimit() const;
        int                         getUserLimit() const;
        void                        setUserLimit(int limit);
        void                        removeUserLimit();

    //--- AJOUTE : string complet des modes actifs (ex "+itk") ---
        std::string                 getModeString() const;


    // --> my part

    void                        addInvitedUser(Client* client);
    void                        removeInvitedUser(Client* client);
    bool                        isInvited(Client* client) const;

    const std::vector<Client*>& getOperators() const;
    bool                        checkPassword(const std::string& pass) const;
    bool                        hasTopic() const;
};

#endif