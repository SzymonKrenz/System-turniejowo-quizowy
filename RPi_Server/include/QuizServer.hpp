#pragma once
#include <string>
#include <crow.h>
#include <mutex>
#include <filesystem>
#include <unordered_map>
#include <unordered_set>
#include "QuestionBank.hpp"
#include "QuizEngine.hpp"


class QuizServer{
    private:
        QuizEngine engine;
        QuestionBank questionBank;
        crow::SimpleApp app;
        mutable std::mutex engineMutex;
        std::filesystem::path webDir;
        std::filesystem::path imagesDir;
        std::unordered_set<crow::websocket::connection*> hostClients;
        std::unordered_set<crow::websocket::connection*> screenClients;
        std::unordered_map<crow::websocket::connection*, std::string> buzzerClients;
        void setupRoutes();
        void handleHostMessage(crow::websocket::connection& conn, const std::string& data);
        void handleBuzzerMessage(crow::websocket::connection& conn, const std::string& data);
        void handleBuzzerDisconnect(crow::websocket::connection& conn);
        void broadcastAllUnlocked();
        std::string buildHostPayload() const;
        std::string buildScreenPayload() const;
        std::string buildBuzzerPayload() const;
        std::string readFile(const std::filesystem::path& path) const;
    public:
        QuizServer(const std::filesystem::path& questionPath, const std::filesystem::path& webDir, const std::filesystem::path& imagesDir);

        void run(int port);

};