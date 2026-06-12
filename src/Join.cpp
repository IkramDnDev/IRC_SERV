#include "../includes/Utils.hpp"
#include "../includes/Server.hpp"
#include "../includes/Client.hpp"
#include "../includes/Message.hpp"

void handle_join_request(Server &server, Client &client, Message &msg)
{
    (void)server;
    (void)client;
    (void)msg;
    //cette code selemnt pour tester les channels pour la commande Whois
    /*
    if (msg.args.empty())
        return;

    std::string channel_name = msg.args[0];

    if (channel_name[0] != '#')
        channel_name = "#" + channel_name;

    // On ajoute le client dans le canal
    // Dans handle_join_request :
    server.getChannels()[channel_name].addMember(&client);

    // SI TU AS UN SETTER, TU FAIS ÇA :
    server.getChannels()[channel_name].setName(channel_name);

    // ==================== CODE DE TEST SEULEMENT ====================
    std::cout << "\n--- [TEST JOIN] DEBUT DU VERIFICATION ---" << std::endl;
    
    // 1. On récupère le canal qu'on vient de cibler
    Channel &test_channel = server.getChannels()[channel_name];
    
    // 2. On affiche la taille du vecteur _members de ce canal
    std::cout << "Nom du canal cree : " << test_channel.getName() << std::endl;
    std::cout << "Nombre de membres dans " << channel_name << " : " << test_channel.getMembers().size() << std::endl;
    
    // 3. On vérifie directement si notre client est dedans avec isMember
    if (test_channel.isMember(&client))
    {
        std::cout << "✅ SUCCESS : Le client '" << client.getNickname() << "' (Adresse: " << &client << ") est bien dans le canal !" << std::endl;
    }
    else
    {
        std::cout << "❌ ERROR : Le client n'est PAS trouve dans le canal !" << std::endl;
    }
    std::cout << "--- [TEST JOIN] FIN DU VERIFICATION ---\n" << std::endl;
    // ================================================================

    std::string reply = ":" + client.getNickname() + "!" + client.getUsername() + "@" + client.getHostName() + " JOIN :" + channel_name + "\r\n";
    client.envoyerMessage(reply);
    */
}
