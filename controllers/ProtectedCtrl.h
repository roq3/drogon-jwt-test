#pragma once

#include <drogon/HttpController.h>
#include "../plugins/JWT.h"

using namespace drogon;

class ProtectedCtrl : public HttpController<ProtectedCtrl>
{
public:
    METHOD_LIST_BEGIN
    ADD_METHOD_TO(ProtectedCtrl::getData, "/protected", Get);
    METHOD_LIST_END

    void getData(const HttpRequestPtr& req, std::function<void (const HttpResponsePtr &)> &&callback);
};