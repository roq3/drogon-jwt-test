#include "ProtectedCtrl.h"
#include "../plugins/JWT.h"

void ProtectedCtrl::getData(const HttpRequestPtr& req, std::function<void (const HttpResponsePtr &)> &&callback)
{
    LOG_INFO << "Protected data request received";

    // Sprawdź nagłówek Authorization
    auto authHeader = req->getHeader("Authorization");
    if (authHeader.empty() || !authHeader.starts_with("Bearer "))
    {
        LOG_ERROR << "Missing or invalid Authorization header";
        auto resp = HttpResponse::newHttpResponse();
        resp->setStatusCode(k401Unauthorized);
        resp->setBody("Missing or invalid Authorization header");
        callback(resp);
        return;
    }

    // Wyciągnij token
    std::string token = authHeader.substr(7); // Usuń "Bearer "

    // Zdekoduj token
    JWTimpl jwt("secret");
    try {
        auto decoded = jwt.decode(token);
        // Jeśli dotarliśmy tutaj, token jest ważny

        // Pobierz username z payload
        std::string username = decoded.payload().get_claim_value<std::string>("username");

        LOG_INFO << "Access granted for user: " << username;

        // Zwróć chronione dane
        Json::Value respJson;
        respJson["message"] = "Access granted to protected data";
        respJson["user"] = username;
        respJson["data"] = "This is sensitive information";

        auto resp = HttpResponse::newHttpJsonResponse(respJson);
        callback(resp);
    } catch (const std::exception& e) {
        LOG_ERROR << "Invalid token: " << e.what();
        auto resp = HttpResponse::newHttpResponse();
        resp->setStatusCode(k401Unauthorized);
        resp->setBody("Invalid or expired token");
        callback(resp);
    }
}