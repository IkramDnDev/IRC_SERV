*This project has been created as part of the 42 curriculum by [mez-zahi], [idahhan], [sellyani].*

---

<div align="center">

# 📡 ft_irc

### A fully functional IRC server built in C++98

![C++](https://img.shields.io/badge/Language-C%2B%2B98-blue)
![42](https://img.shields.io/badge/School-42-black)
![Network](https://img.shields.io/badge/Topic-Network%20Programming-green)
![Status](https://img.shields.io/badge/Status-Completed-brightgreen)
![Bonus](https://img.shields.io/badge/Bonus-Bot%20%7C%20File%20Transfer-purple)

</div>

---

## 📋 Table of Contents

- [Description](#-description)
- [Features](#-features)
- [Architecture](#-architecture)
- [Server Preview](#-server-preview)
- [Instructions](#-instructions)
- [Supported Commands](#-supported-commands)
- [Usage Examples](#-usage-examples)
- [Bonus](#-bonus)
- [Technical Choices](#-technical-choices)
- [Resources](#-resources)

---

## 📖 Description

**ft_irc** is a project from the **42 school curriculum** that requires building a fully functional **IRC (Internet Relay Chat) server** from scratch, written entirely in **C++98**.

IRC is a text-based communication protocol that has been widely used since the late 1980s for real-time messaging, group chats (channels), and direct messaging between users. The protocol is defined in a series of RFCs (Request For Comments), most notably **RFC 1459** and **RFC 2812**.

The goal of this project is to deeply understand how **network programming** works at a low level — including TCP sockets, non-blocking I/O, and the multiplexing of multiple simultaneous connections — while also implementing a real, standards-compliant protocol that actual IRC clients (such as LimeChat or HexChat) can connect to without any modification.

This project was developed by a team of **3 students** and covers:

- Low-level socket programming using the **BSD socket API**
- Event-driven I/O with **`poll()`** (no forking, no threading)
- Full implementation of the **IRC client protocol**
- Robust parsing of IRC messages according to the RFC grammar
- Channel and user state management
- Operator privilege system
- Bonus: an **IRC Bot** and **file transfer** between clients

> ⚠️ No external libraries were used. No `boost`, no `libevent`, no multi-threading. Everything is built from scratch using only C++98 and POSIX APIs.

---

## ✨ Features

### Connection & Authentication
- Password-protected server access
- Nickname and username registration
- Proper welcome sequence (`RPL_WELCOME`, `RPL_YOURHOST`, etc.)
- Graceful handling of client disconnections

### Channels
- Create and join channels with `JOIN`
- Leave channels with `PART`
- Send messages to channels with `PRIVMSG`
- Broadcast topic with `TOPIC`
- Kick users with `KICK`
- Invite users with `INVITE`

### Channel Modes (MODE)
| Mode | Symbol | Description |
|------|--------|-------------|
| Invite-only | `+i` | Only invited users can join |
| Topic restriction | `+t` | Only operators can change the topic |
| Channel key (password) | `+k` | Channel requires a password to join |
| Operator privilege | `+o` | Grant/revoke operator status to a user |
| User limit | `+l` | Set a maximum number of users in the channel |

### Operator Privileges
- Channel operators can kick, invite, set topic, and change modes
- Operators are marked with `@` in the user list

### Error Handling
- Full set of IRC numeric error replies (e.g., `ERR_NOSUCHNICK`, `ERR_ALREADYREGISTRED`, `ERR_CHANOPRIVSNEEDED`, etc.)
- Input sanitization and protection against malformed messages
- No crash on unexpected input or edge cases

---

## 🏗️ Architecture

The server follows an **event-driven, single-threaded** architecture:

```
┌─────────────────────────────────────────────┐
│                  ft_irc Server               │
│                                             │
│  ┌──────────┐     ┌──────────────────────┐  │
│  │  poll()  │────▶│   Event Loop         │  │
│  └──────────┘     │  (main loop)         │  │
│                   └──────────┬───────────┘  │
│                              │              │
│            ┌─────────────────┼──────────┐   │
│            ▼                 ▼          ▼   │
│      ┌──────────┐    ┌──────────┐  ┌──────┐ │
│      │  Server  │    │  Client  │  │ Chan │ │
│      │  Socket  │    │  Parser  │  │ Mgr  │ │
│      └──────────┘    └──────────┘  └──────┘ │
└─────────────────────────────────────────────┘
```

- **Server Socket** — Listens for new TCP connections on the given port
- **poll()** — Monitors all file descriptors (server + all clients) for read/write events without blocking
- **Client Parser** — Reads and parses incoming IRC messages per client, handling partial reads
- **Channel Manager** — Maintains the list of channels, their members, modes, and operators

---

## 🖥️ Server Preview

Here is a preview of the graphical interface of the `ft_irc` server when launched:

### IRC Server — Startup Screen
> The server displays a custom ASCII banner with the current port, masked password, and running status.

![ft_irc Server](images/1.png)

### IRC Bot — Startup Screen
> The bot connects automatically to the server and displays its target host, port, and connection status.

![ft_irc Bot](images/2.png)

> 📁 Screenshots are located in the `assets/` folder at the root of the repository.

---

## 🚀 Instructions

### Requirements

- A Unix-based OS (Linux or macOS)
- `g++` compiler with C++98 support
- `make`
- An IRC client: **LimeChat** (macOS) or **nc** (for manual testing)

### Compilation

Clone the repository and compile:

```bash
git clone https://github.com/<your-repo>/ft_irc.git
cd ft_irc
make
```

This produces the `ircserv` binary at the root of the project.

Available `make` targets:

| Target | Description |
|--------|-------------|
| `make` | Compile the project |
| `make clean` | Remove object files |
| `make fclean` | Remove object files and binary |
| `make re` | Full recompile from scratch |

### Running the Server

```bash
./ircserv <port> <password>
```

| Argument | Description | Example |
|----------|-------------|---------|
| `<port>` | TCP port to listen on (1024–65535) | `6666` |
| `<password>` | Connection password for clients | `secret` |

**Example:**
```bash
./ircserv 6666 secret
```

The server will display the custom startup banner and begin waiting for connections.

### Connecting with LimeChat

1. Open **LimeChat**
2. Go to **File → Server List**
3. Add a new server:
   - **Server:** `localhost`
   - **Port:** `6666`
   - **Password:** `secret`
   - **Nickname:** anything you want
4. Click **Connect**

### Connecting with nc (for testing)

```bash
nc localhost 6666
```

Then type IRC commands manually:

```
PASS secret
NICK mynick
USER myuser 0 * :My Real Name
```

---

## 💬 Supported Commands

| Command | Syntax | Description |
|---------|--------|-------------|
| `PASS` | `PASS <password>` | Authenticate with the server password |
| `NICK` | `NICK <nickname>` | Set or change your nickname |
| `USER` | `USER <user> 0 * :<realname>` | Register your username and real name |
| `JOIN` | `JOIN <#channel> [key]` | Join a channel (with optional password) |
| `PART` | `PART <#channel> [reason]` | Leave a channel |
| `PRIVMSG` | `PRIVMSG <target> :<message>` | Send a message to a user or channel |
| `NOTICE` | `NOTICE <target> :<message>` | Send a notice (no auto-reply) |
| `KICK` | `KICK <#channel> <user> [reason]` | Kick a user from a channel (op only) |
| `INVITE` | `INVITE <user> <#channel>` | Invite a user to a channel (op only) |
| `TOPIC` | `TOPIC <#channel> [:<topic>]` | View or change the channel topic |
| `MODE` | `MODE <#channel> <+/-modes> [params]` | Set channel modes |
| `QUIT` | `QUIT [:<reason>]` | Disconnect from the server |
| `PING` | `PING <token>` | Ping the server (keep-alive) |

---

## 🧪 Usage Examples

### Basic connection and messaging

```
# Terminal 1 — connect as Alice
nc localhost 6666
PASS secret
NICK Alice
USER alice 0 * :Alice Smith

# Terminal 2 — connect as Bob
nc localhost 6666
PASS secret
NICK Bob
USER bob 0 * :Bob Jones

# Alice joins a channel
JOIN #general

# Bob joins the same channel
JOIN #general

# Alice sends a message
PRIVMSG #general :Hello everyone!

# Bob replies
PRIVMSG #general :Hey Alice!
```

### Using channel modes

```
# Give Bob operator status
MODE #general +o Bob

# Set a channel password
MODE #general +k mypassword

# Limit channel to 10 users
MODE #general +l 10

# Make channel invite-only
MODE #general +i

# Invite Charlie to the invite-only channel
INVITE Charlie #general
```

### Kicking a user

```
KICK #general Bob :Please follow the rules
```

---

## 🌟 Bonus

This project includes two bonus features that go beyond the mandatory requirements:

### 🤖 IRC Bot

An **IRC Bot** was implemented as a separate program that connects to the `ft_irc` server just like a regular IRC client.

**Features of the bot:**
- Connects automatically to the server at a given host and port
- Joins channels and listens for commands
- Responds to user messages with predefined or dynamic replies
- Displays a custom startup interface showing target host, port, and connection status (see [Server Preview](#-server-preview))

**Running the bot:**
```bash
./ircbot <host> <port> <password>
```

**Example:**
```bash
./ircbot 127.0.0.1 6666 secret
```

Once running, the bot joins the server and can be interacted with directly from any IRC client connected to the same server.

---

### 📁 File Transfer (DCC)

A **file transfer** feature was implemented between IRC clients using the **DCC (Direct Client-to-Client)** protocol, which is a classic IRC extension for peer-to-peer communication.

**How it works:**
- A sender initiates a DCC SEND request to another user via `PRIVMSG`
- The receiver accepts the request and establishes a direct TCP connection with the sender
- The file is transferred directly between the two clients, bypassing the server

**Usage example:**
```
# Send a file to Bob
PRIVMSG Bob :DCC SEND myfile.txt 2130706433 5001 1024
```

- `2130706433` — sender IP in decimal format (`127.0.0.1`)
- `5001` — port the sender is listening on
- `1024` — file size in bytes

---

## ⚙️ Technical Choices

### Why `poll()` and not `select()` or `epoll()`?
We chose `poll()` because it is **portable** (works on both Linux and macOS), has no hard file descriptor limit like `select()`, and is sufficient for the scale of this project. `epoll()` is Linux-only and would have reduced portability.

### Why C++98?
This is a requirement of the 42 project specification. It forces us to write without modern C++ conveniences (no `auto`, no lambdas, no `std::thread`) and develop a deeper understanding of the language fundamentals.

### Why no fork/thread?
The IRC protocol is designed to be handled in a single event loop. Using `poll()` to multiplex all connections avoids the complexity and race conditions of multi-threaded programming while still serving many clients simultaneously.

### Message parsing
IRC messages follow a strict format defined in RFC 1459:
```
[:prefix] COMMAND [params] [:trailing]
```
We implemented a custom parser that handles this format, including edge cases like missing prefixes, multi-parameter commands, and trailing parameters with spaces.

---

## 📚 Resources

### IRC Protocol & RFCs
- [RFC 1459 — Internet Relay Chat Protocol](https://datatracker.ietf.org/doc/html/rfc1459) — The original and foundational IRC specification
- [RFC 2812 — IRC: Client Protocol](https://datatracker.ietf.org/doc/html/rfc2812) — Updated and more precise client protocol specification
- [RFC 2813 — IRC: Server Protocol](https://datatracker.ietf.org/doc/html/rfc2813) — Server-to-server protocol details
- [Modern IRC Documentation](https://modern.ircdocs.horse/) — A modern, well-structured and readable reference for IRC commands, modes, and numeric replies
- [IRC Numerics Reference](https://www.alien.net.au/irc/irc2numerics.html) — Complete list of IRC server numeric replies
- [DCC Protocol Reference](https://www.irchelp.org/protocol/dccspec.html) — Specification for Direct Client-to-Client file transfer

### Network Programming
- [Beej's Guide to Network Programming](https://beej.us/guide/bgnet/) — The essential reference for socket programming in C/C++
- [The Linux Programming Interface — Chapter 63: I/O Multiplexing](https://man7.org/tlpi/) — Deep dive into `poll()`, `select()`, and `epoll()`
- [IBM Developer: Non-blocking I/O](https://developer.ibm.com/articles/au-nonblockingn/) — Overview of non-blocking socket techniques

### C++ References
- [cppreference.com](https://en.cppreference.com/w/) — Complete C++ standard library reference
- [42 C++ Piscine Notes](https://github.com/42-cursus) — Useful community notes on C++98 patterns

---

### 🤖 AI Usage

**AI tool used:** Claude (by Anthropic)

AI was used during this project for the following specific tasks:

1. **Debugging and error correction** — When encountering hard-to-find bugs (e.g., in socket read/write handling, buffer management, or client state transitions), AI was used to help identify the root cause and suggest fixes. All fixes were reviewed and understood by the team before being applied.

2. **Understanding the IRC protocol and RFCs** — The RFC documents are dense and sometimes ambiguous. AI was used to clarify the behavior of specific commands, explain the expected server responses (numeric replies), and understand edge cases in the protocol (e.g., how `MODE` parameters should be parsed, what happens when a user sends `JOIN` to a channel they are already in, etc.).

AI was **not** used to write the core implementation of the project. All design decisions, architecture, and code were produced by the team.

---

<div >

```
                                    ███████╗████████╗     ██╗██████╗  ██████╗
                                    ██╔════╝╚══██╔══╝     ██║██╔══██╗██╔════╝
                                    █████╗     ██║        ██║██████╔╝██║
                                    ██╔══╝     ██║        ██║██╔══██╗██║
                                    ██║        ██║        ██║██║  ██║╚██████╗
                                    ╚═╝        ╚═╝        ╚═╝╚═╝  ╚═╝ ╚═════╝
```

### 🏁 Project completed as part of the 42 curriculum

> *"The best way to learn network programming is to build a server that actually works."*

---

⭐ If you found this project useful, feel free to give it a star!

Made with ☕ and sleepless nights at **42** by

[**mez-zahi**](https://github.com/MOH-SSIN) · [**idahhan**](https://github.com/idahhan) · [**sellayni**](https://github.com/sellayni)

---

*ft_irc © 2025 — 42 School Project*

</div>