#pragma once
#include <string>
#include "nlohmann/json.hpp"

namespace switify_s2 {
inline constexpr char deviceName[] = "Switify S2";
inline constexpr char credentialsPath[] = "/config/Switify/credentials-s2-v2.json";

// Pass the same public client ID used for the client token and Login5.
// Retain the original device identity and session public key from cspot.
inline std::string pairingInfo(const std::string& original, const char* clientId) {
    auto info = nlohmann::json::parse(original);
    info["clientID"] = clientId;
    info["version"] = "2.9.0";
    info["resolverVersion"] = "1";
    info["supported_capabilities"] = 1;
    info["scope"] = "streaming";
    info["tokenType"] = "default";
    info["availability"] = "";
    info["spotifyError"] = 0;
    info["deviceType"] = "SPEAKER";
    return info.dump();
}
}
