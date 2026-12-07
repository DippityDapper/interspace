#pragma once

#include "igneous/networking/NetworkClient.hpp"

#include <memory>
#include <vector>

#include "interspace/shared/network/NetworkPackets.hpp"

namespace Interspace::Client
{
    class Client
    {
      private:
        std::unique_ptr<Engine::NetworkClient> netClient;

      public:
        Engine::NetworkInterface* netInterface = nullptr;
        Engine::IdentityProvider* identity = nullptr;

        Client(std::unique_ptr<Engine::NetworkInterface> _netInterface, std::unique_ptr<Engine::IdentityProvider> _identity);

        uint64_t GetMyId() const;
        std::string GetMyUsername() const;

        void SendToServer(const std::vector<uint8_t>& data, Engine::TransportType flags);

        void Clean();

        template<typename T>
        void ConnectToEvent(NetMessageType messageType, T* instance, void (T::*callback)(const std::vector<uint8_t>& data))
        {
            netClient->ConnectToHandler(static_cast<uint16_t>(messageType),
                    [instance, callback](uint32_t /*peerId*/, const std::vector<uint8_t>& data)
                    { (instance->*callback)(data); });
        }
    };
}
