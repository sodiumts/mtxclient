#pragma once

#include <mtx/events/call_encryption.hpp>
#if __has_include(<nlohmann/json_fwd.hpp>)
#include <nlohmann/json_fwd.hpp>
#else
#include <nlohmann/json.hpp>
#endif

#include "mtx/events/common.hpp"

namespace mtx {
namespace events {
namespace msg {

struct CallEncryptionKeysMember {
    std::string claimed_device_id;
    std::string id = "";
};

struct CallEncryptionKeysSession {
  std::string call_id;
  std::string application;
  std::string scope;
};

struct CallEncryptionKeys {
    struct Key {
        int index;
        std::string key;
    } keys;

    std::string room_id;
    CallEncryptionKeysMember member;
    CallEncryptionKeysSession session;
    int64_t sent_ts;
};

void from_json(const nlohmann::json &obj, CallEncryptionKeys::Key &key);
void to_json(nlohmann::json &obj, const CallEncryptionKeys::Key &key);
void from_json(const nlohmann::json &obj, CallEncryptionKeysMember &member);
void to_json(nlohmann::json &obj, const CallEncryptionKeysMember &member);
void from_json(const nlohmann::json &obj, CallEncryptionKeysSession &session);
void to_json(nlohmann::json &obj, const CallEncryptionKeysSession &session);
void from_json(const nlohmann::json &obj, CallEncryptionKeys &keys);
void to_json(nlohmann::json &obj, const CallEncryptionKeys &keys);

}
}
}
