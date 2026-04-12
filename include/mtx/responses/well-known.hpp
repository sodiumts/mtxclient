#pragma once

/// @file
/// @brief Response for .well-known lookup.

#include <optional>

#include <nlohmann/json.hpp>

namespace mtx {
namespace responses {
//! The info about this server.
struct ServerInformation
{
    //! Required. The base URL for client-server connections.
    std::string base_url;

    friend void from_json(const nlohmann::json &obj, ServerInformation &response);
};

//! msc4143 rtc_foci in .well-known client foci
struct RTCFoci
{
    std::string type;
    nlohmann::json data;

    friend void from_json(const nlohmann::json &obj, RTCFoci &transport);
};

//! Response from the `GET /.well-known/matrix/client` endpoint.
//! May also be returned from `POST /_matrix/client/r0/login`.
//
//! Gets discovery information about the domain
struct WellKnown
{
    //! Required. Used by clients to discover homeserver information.
    ServerInformation homeserver;
    //! Used by clients to discover identity server information.
    std::optional<ServerInformation> identity_server;
    //! Used for servers that support MatrixRTC backends like livekit
    std::optional<std::vector<RTCFoci>> rtc_transports;

    friend void from_json(const nlohmann::json &obj, WellKnown &response);
};
}
}
