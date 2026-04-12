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

void from_json(const nlohmann::json &obj, CallMember &c)
{
    if (obj.empty()) {
        // leave event
        c.application.clear();
        c.call_id.clear();
        c.scope.clear();
        c.device_id.clear();
        c.membership_id.clear();
        c.expires = 0;
        c.created_ts = 0;
        c.intent.clear();
        c.foci_preferred.clear();
        c.focus_active.reset();
        return;
    }

    c.application   = obj.value("application", "");
    c.call_id       = obj.value("call_id", "");
    c.scope         = obj.value("scope", "");
    c.device_id     = obj.value("device_id", "");
    c.expires       = obj.value("expires", int64_t{0});
    c.intent        = obj.value("m.call.intent", "");
    c.membership_id = obj.value("membershipID", "");
    c.created_ts    = obj.value("created_ts", int64_t{0});

    if (obj.contains("foci_preferred") && obj["foci_preferred"].is_array())
        c.foci_preferred = obj["foci_preferred"].get<std::vector<CallMemberFocus>>();

    if (obj.contains("focus_active") && !obj["focus_active"].is_null())
        c.focus_active = obj["focus_active"].get<CallMemberActiveFocus>();
}

void to_json(nlohmann::json &obj, const CallMember &c)
{
    // Leave event
    if (c.application.empty()) {
        obj = json::object();
        return;
    }

    obj["application"]   = c.application;
    obj["call_id"]       = c.call_id;
    obj["scope"]         = c.scope;
    obj["device_id"]     = c.device_id;
    obj["expires"]       = c.expires;
    obj["m.call.intent"] = c.intent;
    obj["foci_preferred"]= c.foci_preferred;
    obj["membershipID"]  = c.membership_id;
    obj["created_ts"]    = c.created_ts;

    if (c.focus_active.has_value())
        obj["focus_active"] = c.focus_active.value();
}

} // namespace state
} // namespace events
} // namespace mtx
