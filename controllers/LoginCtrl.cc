#include "LoginCtrl.h"
#include "../plugins/JWT.h"

void LoginCtrl::login(const HttpRequestPtr& req, std::function<void (const HttpResponsePtr &)> &&callback)
{
    LOG_INFO << "Login request received";
    auto json = req->getJsonObject();
    if (!json)
    {
        LOG_ERROR << "Invalid JSON";
        auto resp = HttpResponse::newHttpResponse();
        resp->setStatusCode(k400BadRequest);
        resp->setBody("Invalid JSON");
        callback(resp);
        return;
    }

    std::string username = (*json)["username"].asString();
    std::string password = (*json)["password"].asString();
    LOG_INFO << "Username: " << username << ", Password: " << password;

    // Simple hardcoded check
    if (username == "admin" && password == "password")
    {
        LOG_INFO << "Credentials valid, generating token";
        // Generate JWT token
        JWTimpl jwt("secret"); // Use a proper secret

        std::map<std::string, std::string> payload;
        payload["username"] = username;

        std::string token = jwt.encode(payload);
        LOG_INFO << "Token generated: " << token;

        Json::Value respJson;
        respJson["token"] = token;

        auto resp = HttpResponse::newHttpJsonResponse(respJson);
        callback(resp);
    }
    else
    {
        auto resp = HttpResponse::newHttpResponse();
        resp->setStatusCode(k401Unauthorized);
        resp->setBody("Invalid credentials");
        callback(resp);
    }
}