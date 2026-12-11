#pragma once
#include <string>
#include <nlohmann/json.hpp>

class Team {
private:
    std::string name;
    int score;
    bool connected;

public:
    explicit Team(const std::string& teamName);
    const std::string& getName() const;
    int getScore() const;
    void addPoints(int points);
    nlohmann::json toJson() const;
    bool isConnected() const;
    void setConnected(bool status);
    void resetScore();
};