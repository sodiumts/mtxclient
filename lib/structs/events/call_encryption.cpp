#include <nlohmann/json.hpp>
#include <optional>

#include "mtx/events/call_encryption.hpp"


namespace mtx {
namespace events {
namespace msg {
    void from_json(const nlohmann::json &obj, CallEncryptionKeys::Key &key) {
        key.index = obj.at("index").get<int>();
        key.key   = obj.at("key").get<std::string>();
    }

    void to_json(nlohmann::json &obj, const CallEncryptionKeys::Key &key) {
        obj["index"] = key.index;
        obj["key"]   = key.key;
    }

    void from_json(const nlohmann::json &obj, CallEncryptionKeysMember &member) {
        member.claimed_device_id = obj.at("claimed_device_id").get<std::string>();
        member.id = obj.value("id", "");
    }

    void to_json(nlohmann::json &obj, const CallEncryptionKeysMember &member) {
        obj["claimed_device_id"] = member.claimed_device_id;
        obj["id"]                = member.id;
    }

    void from_json(const nlohmann::json &obj, CallEncryptionKeysSession &session) {
        session.call_id     = obj.at("call_id").get<std::string>();
        session.application = obj.at("application").get<std::string>();
        session.scope       = obj.at("scope").get<std::string>();
    }

    void to_json(nlohmann::json &obj, const CallEncryptionKeysSession &session) {
        obj["call_id"]     = session.call_id;
        obj["application"] = session.application;
        obj["scope"]       = session.scope;
    }

    void from_json(const nlohmann::json &obj, CallEncryptionKeys &keys) {
        keys.keys    = obj.at("keys").get<CallEncryptionKeys::Key>();
        keys.room_id = obj.at("room_id").get<std::string>();
        keys.member  = obj.at("member").get<CallEncryptionKeysMember>();
        keys.session = obj.at("session").get<CallEncryptionKeysSession>();
        keys.sent_ts = obj.at("sent_ts").get<int64_t>();
    }

    void to_json(nlohmann::json &obj, const CallEncryptionKeys &keys) {
        obj["keys"]    = keys.keys;
        obj["room_id"] = keys.room_id;
        obj["member"]  = keys.member;
        obj["session"] = keys.session;
        obj["sent_ts"] = keys.sent_ts;
    }
}
}
}
