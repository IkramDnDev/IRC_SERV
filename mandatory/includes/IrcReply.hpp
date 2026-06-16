#ifndef                                                         IRCREPLY_HPP
#define                                                         IRCREPLY_HPP

#define                                                         IRC_SERVER_PREFIX std::string("IRCServer")
#define                                                         IRC_LINE_END "\r\n"

// Le format IRC correct => :prefix CODE target :message

//Errors :
#define RPL_WHOISUSER(requester, nick, user, host, realname)    ":" + IRC_SERVER_PREFIX + " 311 " + requester + " " + nick + " " + user + " " + host + " * :" + realname +  + IRC_LINE_END
#define RPL_ENDOFWHOIS(requester, nick)                         ":" + IRC_SERVER_PREFIX + " 318 " + requester + " " + nick + " :End of /WHOIS list " + IRC_LINE_END
#define RPL_WHOISCHANNELS(target, nick, channels)               ":" + IRC_SERVER_PREFIX + " 319 " + target + " " + nick + " :" + channels + IRC_LINE_END
#define ERR_NOSUCHNICK(client, nick)                            ":" + IRC_SERVER_PREFIX + " 401 " + client + " " + nick + " :No such nick/channel " + IRC_LINE_END
#define ERR_UNKNOWNCOMMAND(target, cmd)                         ":" + IRC_SERVER_PREFIX + " 421 " + target + " " + cmd + " :Unknown command " + IRC_LINE_END
#define ERR_NONICKNAMEGIVEN(target)                             ":" + IRC_SERVER_PREFIX + " 431 " + target + " :No nickname given" + IRC_LINE_END
#define ERR_ERRONEUSNICKNAME(target)                            ":" + IRC_SERVER_PREFIX + " 432 " + target + " :Erroneous nickname " + IRC_LINE_END
#define ERR_NICKNAMEINUSE(target)                               ":" + IRC_SERVER_PREFIX + " 433 " + target + " :Nickname is already in use " + IRC_LINE_END
#define ERR_NOTREGISTERED(target, msg)                          ":" + IRC_SERVER_PREFIX + " 451 " + target + " :" + msg + IRC_LINE_END
#define ERR_NEEDMOREPARAMS(target, command)                     ":" + IRC_SERVER_PREFIX + " 461 " + target + " " + command + " :Not enough parameters " + IRC_LINE_END
#define ERR_ALREADYREGISTRED(target)                            ":" + IRC_SERVER_PREFIX + " 462 " + target + " :You may not reregister " + IRC_LINE_END
#define ERR_PASSWDMISMATCH(target)                              ":" + IRC_SERVER_PREFIX + " 464 " + target + " :Password incorrect " + IRC_LINE_END

//Replays :
#define RPL_WELCOME(target, msg)                                ":" + IRC_SERVER_PREFIX + " 001 " + target + " :" + msg + IRC_LINE_END
#define RPL_NICK(oldnick, username, userhost, newnick)          ":" + oldnick + "!" + username + "@" + userhost + " NICK :" + newnick + IRC_LINE_END

#endif
