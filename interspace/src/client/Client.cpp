#include "interspace/client/Client.hpp"

namespace Interspace::Client
{
    Client::Client(std::unique_ptr<Engine::NetworkInterface> _netInterface, std::unique_ptr<Engine::IdentityProvider> _identity)
    {
        netInterface = _netInterface.get();
        identity = _identity.get();
        netClient = std::make_unique<Engine::NetworkClient>(std::move(_netInterface), std::move(_identity));
    }

    uint64_t Client::GetMyId() const
    {
        return netClient->GetMyId();
    }

    std::string Client::GetMyUsername() const
    {
        return netClient->GetMyUsername();
    }

    void Client::SendToServer(const std::vector<uint8_t>& data, Engine::TransportType flags)
    {
        netClient->SendToServer(data, flags);
    }

    void Client::Clean()
    {
        netClient->Clean();
    }
}
