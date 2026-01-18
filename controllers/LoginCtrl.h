#pragma once

#include <drogon/HttpController.h>
#include "../plugins/JWTplugin.h"

using namespace drogon;

class LoginCtrl : public drogon::HttpController<LoginCtrl>
{
  public:
    METHOD_LIST_BEGIN
    // use METHOD_ADD to add your custom processing function here;
    // METHOD_ADD(LoginCtrl::get, "/{2}/{1}", Get); // path is /LoginCtrl/{arg2}/{arg1}
    // METHOD_ADD(LoginCtrl::your_method_name, "/{1}/{2}/list", Get); // path is /LoginCtrl/{arg1}/{arg2}/list
    // ADD_METHOD_TO(LoginCtrl::your_method_name, "/absolute/path/{1}/{2}/list", Get); // path is /absolute/path/{arg1}/{arg2}/list

    ADD_METHOD_TO(LoginCtrl::login, "/login", Post);

    METHOD_LIST_END
    // your declaration of processing function maybe like this:
    // void get(const HttpRequestPtr& req, std::function<void (const HttpResponsePtr &)> &&callback , int p1, std::string p2);
    void login(const HttpRequestPtr& req, std::function<void (const HttpResponsePtr &)> &&callback);
};