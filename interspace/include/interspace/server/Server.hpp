#pragma once

#include "igneous/networking/NetworkServer.hpp"

#include <memory>
#include <string>
#include <vector>

#include "interspace/shared/network/NetworkPackets.hpp"

namespace Interspace::Server
{
    class Server
    {
      private:
        std::unique_ptr<Engine::NetworkServer> netServer;

      public:
        Engine::NetworkInterface* netInterface = nullptr;
        Engine::IdentityProvider* identity = nullptr;

        explicit Server(std::unique_ptr<Engine::NetworkInterface> _netInterface, std::unique_ptr<Engine::IdentityProvider> _identity);

        void SendToClient(uint32_t peerId, const std::vector<uint8_t>& data, Engine::TransportType flags);

        void ConnectClient(uint64_t clientId, const std::string& username, uint32_t peerId);
        void DisconnectClient(uint64_t clientId);
        uint64_t GetClientId(uint32_t peerId);
        std::string GetUsername(uint32_t peerId);
        std::vector<uint32_t> GetPeers();

        void Clean();

        template<typename T>
        void ConnectToEvent(NetMessageType messageType, T* instance, void (T::*callback)(const std::vector<uint8_t>& data, uint32_t peerId))
        {
            netServer->ConnectToHandler(static_cast<uint16_t>(messageType),
                    [instance, callback](uint32_t peerId, const std::vector<uint8_t>& data)
                    { (instance->*callback)(data, peerId); });
        }
    };
}
