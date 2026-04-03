#include "mtx/responses/matrix_openid_token.hpp"

#include <nlohmann/json.hpp>

namespace mtx::responses {
    void from_json(const nlohmann::json &obj, MatrixOpenidToken &c) {
        c.access_token = obj["access_token"];
        c.token_type = obj["token_type"];
        c.matrix_server_name = obj["matrix_server_name"];
        c.expires_in = obj["expires_in"];
    }

}
