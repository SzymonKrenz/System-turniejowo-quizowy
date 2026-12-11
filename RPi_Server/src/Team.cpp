#include "QuizExceptions.hpp"
#include "Team.hpp"
Team::Team(const std::string& teamName) : name(teamName), score(0), connected(false) {
    if (teamName.empty()) {
        throw InvalidArgumentException("Nazwa druzyny nie może byc pusta.");
    }

}
const std::string& Team::getName() const{
    return name;
}
int Team::getScore() const{
    return score;
}

bool Team::isConnected() const{
    return connected;
}
void Team::addPoints(int points) {
    score += points;
}
void Team::setConnected(bool status) {
    connected = status;
}
void Team::resetScore() {
    score = 0;
}
nlohmann::json Team::toJson() const {
    nlohmann::json j;
    j["name"] = name;
    j["score"] = score;
    j["connected"] = connected;
    return j;
}