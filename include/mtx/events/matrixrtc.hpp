#pragma once

#include <string_view>
#if __has_include(<nlohmann/json_fwd.hpp>)
#include <nlohmann/json_fwd.hpp>
#else
#include <nlohmann/json.hpp>
#endif

#include <optional>
#include <string>
#include <vector>
namespace mtx::events::state {
struct CallMemberFocus {
    std::string type;
    std::string livekit_service_url;
    std::string livekit_alias;
};

struct CallMemberActiveFocus {
    std::string type;
    std::string focus_selection;
};

struct CallMemberMembership {
    std::string application;
    std::string call_id;
    std::string scope;
    std::string device_id;
    std::string membership_id;
    int64_t expires;
    int64_t created_ts;
    std::string intent;
    std::vector<CallMemberFocus> foci_preferred;
    std::optional<CallMemberActiveFocus> focus_active;
};

constexpr std::string_view CALL_MEMBER_EVENT_TYPE = "org.matrix.msc3401.call.member";

struct CallMember {
    std::vector<CallMemberMembership> memberships;
    bool empty = true;
};

void from_json(const nlohmann::json &obj, CallMemberFocus &f);
void to_json(nlohmann::json &obj, const CallMemberFocus &f);

void from_json(const nlohmann::json &obj, CallMemberActiveFocus &f);
void to_json(nlohmann::json &ojb, const CallMemberActiveFocus &f);

void from_json(const nlohmann::json &obj, CallMemberMembership &m);
void to_json(nlohmann::json &obj, const CallMemberMembership &m);

void from_json(const nlohmann::json &obj, CallMember &c);
void to_json(nlohmann::json &obj, const CallMember &c);

};
