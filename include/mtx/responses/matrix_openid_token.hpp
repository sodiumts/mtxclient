#pragma once

#if __has_include(<nlohmann/json_fwd.hpp>)
#include <nlohmann/json_fwd.hpp>
#else
#include <nlohmann/json.hpp>
#endif

#include <string>
namespace mtx::responses {


    struct MatrixOpenidToken {
        std::string access_token;
        std::string token_type;
        std::string matrix_server_name;
        int expires_in;
    };

    void from_json(const nlohmann::json &obj, MatrixOpenidToken &c);
}
