#pragma once
#include <map>
#include <optional>
#include <string>
#include <nlohmann/json.hpp>
#include "Team.hpp"
#include "QuizExceptions.hpp"
enum class GameState{IDLE,ACTIVE,LOCKED};

class QuizEngine {
    private:
    std::map<std::string, Team> teams;
    GameState state= GameState::IDLE;
    std::optional<std::string> activeTeam;
    public:
    GameState getState() const;
    nlohmann::json toJson() const;
    bool hasTeam(const std::string& teamName) const;
    const Team& getTeam(const std::string& teamName) const;
    const std::optional<std::string>& getActiveTeam() const;
    void addTeam(const std::string& teamName);
    void removeTeam(const std::string& teamName);
    void setTeamConnected(const std::string& teamName, bool connected);
    void addPoints(const std::string& teamName, int points);
    void startRound();
    void resetRound();
    bool handleBuzz(const std::string& teamName);

};