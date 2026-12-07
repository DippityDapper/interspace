#include "interspace/server/Server.hpp"

namespace Interspace::Server
{
    Server::Server(std::unique_ptr<Engine::NetworkInterface> _netInterface, std::unique_ptr<Engine::IdentityProvider> _identity)
    {
        netInterface = _netInterface.get();
        identity = _identity.get();
        netServer = std::make_unique<Engine::NetworkServer>(std::move(_netInterface), std::move(_identity));
    }

    void Server::SendToClient(uint32_t peerId, const std::vector<uint8_t>& data, Engine::TransportType flags)
    {
        netServer->SendToClient(peerId, data, flags);
    }

    void Server::ConnectClient(uint64_t clientId, const std::string& username, uint32_t peerId)
    {
        netServer->ConnectClient(clientId, username, peerId);
    }

    void Server::DisconnectClient(uint64_t clientId)
    {
        netServer->DisconnectClient(clientId);
    }

    uint64_t Server::GetClientId(uint32_t peerId)
    {
        return netServer->GetClientId(peerId);
    }

    std::string Server::GetUsername(uint32_t peerId)
    {
        return netServer->GetUsername(peerId);
    }

    std::vector<uint32_t> Server::GetPeers()
    {
        return netServer->GetPeers();
    }

    void Server::Clean()
    {
        netServer->Clean();
    }
}
