#include <charconv>
#include <iostream>
#include <nlohmann/json.hpp>
#include <string>

#include "mtx/events/matrixrtc.hpp"

using json = nlohmann::json;

namespace mtx {
namespace events {
namespace state {
    void from_json(const nlohmann::json &obj, CallMemberFocus &f)
    {
        f.type                = obj.value("type", "");
        f.livekit_service_url = obj.value("livekit_service_url", "");
        f.livekit_alias       = obj.value("livekit_alias", "");
    }

    void to_json(nlohmann::json &obj, const CallMemberFocus &f)
    {
        obj["type"]                = f.type;
        obj["livekit_service_url"] = f.livekit_service_url;
        obj["livekit_alias"]       = f.livekit_alias;
    }

    void from_json(const nlohmann::json &obj, CallMemberActiveFocus &f)
    {
        f.type            = obj.value("type", "");
        f.focus_selection = obj.value("focus_selection", "");
    }

    void to_json(nlohmann::json &obj, const CallMemberActiveFocus &f)
    {
        obj["type"]            = f.type;
        obj["focus_selection"] = f.focus_selection;
    }

    void from_json(const nlohmann::json &obj, CallMemberMembership &m)
    {
        m.application = obj.value("application", "");
        m.call_id     = obj.value("call_id", "");
        m.scope       = obj.value("scope", "");
        m.device_id   = obj.value("device_id", "");
        m.expires     = obj.value("expires", int64_t{0});
        m.intent      = obj.value("m.call.intent", "");
        m.membership_id = obj.value("membershipID", "");
        m.created_ts = obj.value("created_ts", int64_t{0});

        if (obj.contains("foci_preferred") && obj["foci_preferred"].is_array())
            m.foci_preferred = obj["foci_preferred"].get<std::vector<CallMemberFocus>>();

        if (obj.contains("focus_active") && !obj["focus_active"].is_null())
            m.focus_active = obj["focus_active"].get<CallMemberActiveFocus>();
    }

    void to_json(nlohmann::json &obj, const CallMemberMembership &m)
    {
        obj["application"]    = m.application;
        obj["call_id"]        = m.call_id;
        obj["scope"]          = m.scope;
        obj["device_id"]      = m.device_id;
        obj["expires"]        = m.expires;
        obj["m.call.intent"]  = m.intent;
        obj["foci_preferred"] = m.foci_preferred;
        obj["membershipID"] = m.membership_id;
        obj["created_ts"] = m.created_ts;

        if (m.focus_active.has_value())
            obj["focus_active"] = m.focus_active.value();
    }

    void from_json(const nlohmann::json &obj, CallMember &c)
    {
        if (obj.empty()) {
            // Leave event — content is literally {}
            c.empty = true;
            return;
        }

        c.empty = false;

        if (obj.contains("memberships") && obj["memberships"].is_array()) {
            // Legacy format
            c.memberships = obj["memberships"].get<std::vector<CallMemberMembership>>();
        } else if (obj.contains("application")) {
            // Modern per-device format — single membership at top level
            c.memberships.push_back(obj.get<CallMemberMembership>());
        }
    }

    void to_json(nlohmann::json &obj, const CallMember &c)
    {
        if (c.empty) {
            // Serialize as {} for leave
            return;
        }
        obj["memberships"] = c.memberships;
    }
}
}
}
