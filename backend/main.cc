#include <drogon/drogon.h>
#include <iostream>

int main() {
    // Разрешаем запросы с фронтенда на порту 5173 (CORS)
    drogon::app().registerPostHandlingAdvice(
        [](const drogon::HttpRequestPtr &, const drogon::HttpResponsePtr &resp) {
            resp->addHeader("Access-Control-Allow-Origin", "http://localhost:5173");
            resp->addHeader("Access-Control-Allow-Methods", "GET, POST, PUT, DELETE, OPTIONS");
            resp->addHeader("Access-Control-Allow-Headers", "Content-Type, Authorization");
        });

    // Тестовый маршрут
    drogon::app().registerHandler(
        "/api/health",
        [](const drogon::HttpRequestPtr &,
           std::function<void(const drogon::HttpResponsePtr &)> &&callback) {
            Json::Value ret;
            ret["status"] = "ok";
            ret["message"] = "Привет от C++ Drogon на Linux!";
            callback(drogon::HttpResponse::newHttpJsonResponse(ret));
        },
        {drogon::Get});

    std::cout << "Server running on http://localhost:8080" << std::endl;
    drogon::app().addListener("0.0.0.0", 8080).run();
    return 0;
}