#include "../includes/Channel.hpp"

Channel::Channel() : _nameChannel(""), 
                     _topic(""),
                     _inviteOnly(false),
                     _topicRestricted(false),
                     _hasKey(false),
                     _userLimit(0),
                     _hasUserLimit(false)
{}

Channel::Channel(std::string name) : _nameChannel(name),
                                     _topic(""),
                                     _inviteOnly(false),
                                     _topicRestricted(false),
                                     _hasKey(false),
                                     _userLimit(0),
                                     _hasUserLimit(false)
{}

Channel::~Channel() {}

std::string Channel::getName() const { return this->_nameChannel; }

void Channel::setName(std::string name) { _nameChannel = name; }

const std::vector<Client*>& Channel::getMembers() const { return this->_members; }

// Ajoute un client au canal s'il n'y est pas deja
void Channel::addMember(Client* client)
{
    if (client && !isMember(client))
        this->_members.push_back(client);
}

// Supprime un client du canal (utile si un client se deconnecte)
void Channel::removeMember(Client* client)
{
    if (!client)
        return;
    std::vector<Client*>::iterator it;
    for (it = this->_members.begin(); it != this->_members.end(); ++it)
    {
        if (*it == client)
        {
            this->_members.erase(it);
            break;
        }
    }
    // Si le client quitte le channel, on l'enleve aussi de la liste des operators
    removeOperator(client);
}

// Verifie si un client est present dans ce canal
bool Channel::isMember(Client* client)
{
    if (!client)
        return false;
    std::vector<Client*>::iterator it;
    for (it = this->_members.begin(); it != this->_members.end(); ++it)
    {
        if (*it == client)
            return true;
    }
    return false;
}

// Envoie le message a tous les membres du canal (sauf a senderFd)
void Channel::broadcast(const std::string &message, int senderFd)
{
    std::vector<Client*>::iterator it;
    for (it = this->_members.begin(); it != this->_members.end(); ++it)
    {
        if ((*it)->getSocket() != senderFd)
            (*it)->envoyerMessage(message);
    }
}

// =====================================================
// ====================  TOPIC  =======================
// =====================================================

std::string Channel::getTopic() const { return this->_topic; }

void Channel::setTopic(const std::string &topic) { this->_topic = topic; }

// ->
bool Channel::hasTopic() const { return _topicRestricted; }

// =====================================================
// ===========  MODE : operators (+o)  ================
// =====================================================

bool Channel::isOperator(Client* client)
{
    if (!client)
        return false;
    std::vector<Client*>::iterator it;
    for (it = this->_operators.begin(); it != this->_operators.end(); ++it)
    {
        if (*it == client)
            return true;
    }
    return false;
}

// ->

const std::vector<Client*>& Channel::getOperators() const { return _operators; }

void Channel::addOperator(Client* client)
{
    if (client && !isOperator(client))
        this->_operators.push_back(client);
}

void Channel::removeOperator(Client* client)
{
    if (!client)
        return;
    std::vector<Client*>::iterator it;
    for (it = this->_operators.begin(); it != this->_operators.end(); ++it)
    {
        if (*it == client)
        {
            this->_operators.erase(it);
            break;
        }
    }
}

// =====================================================
// ===========  MODE : invite-only (+i)  ===============
// =====================================================

bool Channel::isInviteOnly() const { return this->_inviteOnly; }

void Channel::setInviteOnly(bool value) { this->_inviteOnly = value; }

// -> 

void Channel::addInvitedUser(Client* client)
{
    if (!client) return;
    for (size_t i = 0; i < _invitedUsers.size(); ++i)
        if (_invitedUsers[i] == client) return;
    _invitedUsers.push_back(client);
}

void Channel::removeInvitedUser(Client* client)
{
    if (!client) return;
    for (std::vector<Client*>::iterator it = _invitedUsers.begin(); it != _invitedUsers.end(); ++it)
    {
        if (*it == client)
        {
            _invitedUsers.erase(it);
            break;
        }
    }
}

bool Channel::isInvited(Client* client) const
{
    if (!client) return false;
    for (size_t i = 0; i < _invitedUsers.size(); ++i)
        if (_invitedUsers[i] == client) return true;
    return false;
}

// =====================================================
// ===========  MODE : topic restricted (+t)  ==========
// =====================================================

bool Channel::isTopicRestricted() const { return this->_topicRestricted; }

void Channel::setTopicRestricted(bool value) { this->_topicRestricted = value; }

// =====================================================
// ===========  MODE : key / password (+k)  ============
// =====================================================

bool Channel::hasKey() const { return this->_hasKey; }

std::string Channel::getKey() const { return this->_key; }

void Channel::setKey(const std::string &key)
{
    this->_key = key;
    this->_hasKey = true;
}

void Channel::removeKey()
{
    this->_key.clear();
    this->_hasKey = false;
}

// ->

bool Channel::checkPassword(const std::string& pass) const
{
    if (!_hasKey) return true;
    return _key == pass;
}

// =====================================================
// ===========  MODE : user limit (+l)  ================
// =====================================================

bool Channel::hasUserLimit() const { return this->_hasUserLimit; }

int Channel::getUserLimit() const { return this->_userLimit; }

void Channel::setUserLimit(int limit) // handl overflow apres 
{
    this->_userLimit = limit;
    this->_hasUserLimit = true;
}

void Channel::removeUserLimit()
{
    this->_userLimit = 0;
    this->_hasUserLimit = false;
}

// =====================================================
// ===========  MODE : string complet  =================
// =====================================================

std::string Channel::getModeString() const
{
    std::string modes = "+";

    if (this->_inviteOnly)
        modes += "i";
    if (this->_topicRestricted)
        modes += "t";
    if (this->_hasKey)
        modes += "k";
    if (this->_hasUserLimit)
        modes += "l";

    if (modes == "+")
        return "";
    return modes;
}

