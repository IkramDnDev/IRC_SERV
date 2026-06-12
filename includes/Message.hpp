#ifndef MESSAGE_HPP
#define MESSAGE_HPP

#include <string>
#include <vector>

class Message
{
    public :
        std::string              msg_origin;
        std::string              command;
        std::vector<std::string> args;
        Message() : msg_origin(""), command("") {}
};

#endif