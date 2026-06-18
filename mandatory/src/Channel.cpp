#include "../includes/Channel.hpp"

Channel::Channel() : _nameChannel("") {}

Channel::Channel(std::string name) : _nameChannel(name) {}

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

//je doi faire channel pour prowdacst de changemnt de nick
//je dois faire une boucle dans le whois.cpp pour channels