#include "QuizEngine.hpp"
#include "QuizExceptions.hpp"

#include <utility>

QuizEngine::QuizEngine()
    : scoringStrategy(std::make_unique<StandardScoringStrategy>()) {}

QuizEngine::QuizEngine(std::unique_ptr<IScoringStrategy> strategy) {
    setScoringStrategy(std::move(strategy));
}

void QuizEngine::setScoringStrategy(std::unique_ptr<IScoringStrategy> strategy) {
    if (!strategy) {
        throw InvalidArgumentException("Strategia punktacji nie moze byc pusta.");
    }
    scoringStrategy = std::move(strategy);
}

const IScoringStrategy& QuizEngine::getScoringStrategy() const {
    return *scoringStrategy;
}


GameState  QuizEngine::getState() const{
    return state;
}



nlohmann::json QuizEngine::toJson() const{
    nlohmann::json j;
    switch(state){
        case GameState::IDLE:
            j["state"]="IDLE";
            break;
        case GameState::ACTIVE:
            j["state"]="ACTIVE";
            break;
        case GameState::LOCKED:
            j["state"]="LOCKED";
            break;
    }
    if(activeTeam.has_value()){
        j["activeTeam"]= activeTeam.value();
    }
    else{
        j["activeTeam"]=nullptr;
    }
    j["teams"]=nlohmann::json::array();
    for(const auto& [teamName, team]: teams){
        j["teams"].push_back(team.toJson());
    }
    return j;
}

bool QuizEngine::hasTeam(const std::string& teamName) const{
    return teams.contains(teamName);
}

const Team& QuizEngine::getTeam(const std::string& teamName) const{
    if(!teams.contains(teamName)){
        throw TeamNotFoundException("Druzyna o podanej nazwie nie istnieje.");
    }
    return teams.at(teamName);
}


const std::optional<std::string>& QuizEngine::getActiveTeam() const{
    return activeTeam;
}

void QuizEngine::addTeam(const std::string& teamName){
    if(teams.contains(teamName)){
        throw DuplicateTeamException("Druzyna o podanej nazwie juz istnieje. ");
    }
    teams.emplace(teamName, Team(teamName));
}

void QuizEngine::removeTeam(const std::string& teamName){
    if(!teams.contains(teamName)){
        throw TeamNotFoundException("Druzyna o podanej nazwie nie istnieje. ");
    }
    if (activeTeam == teamName) {// jesli aktywna druzyna zostanie usunieta, to wracamy do stanu IDLE i zadna druzyna nie jest aktywna
        activeTeam = std::nullopt;
        state = GameState::IDLE;
    }
    teams.erase(teamName);
}


void QuizEngine::setTeamConnected(const std::string& teamName, bool connected){
    if(!teams.contains(teamName)){
        throw TeamNotFoundException("Druzyna o podanej nazwie nie istnieje. ");
    }
    teams.at(teamName).setConnected(connected);
}

void QuizEngine::addPoints(const std::string& teamName, int points){
    if(!teams.contains(teamName)){
        throw TeamNotFoundException("Druzyna o podanej nazwie nie istnieje. ");
    }
    teams.at(teamName).addPoints(points);
}

int QuizEngine::evaluateAnswer(const std::string& teamName, int questionPoints, bool correctAnswer){
    if(!teams.contains(teamName)){
        throw TeamNotFoundException("Druzyna o podanej nazwie nie istnieje. ");
    }
    const int delta = scoringStrategy->calculateScoreDelta(questionPoints, correctAnswer);
    teams.at(teamName).addPoints(delta);
    return delta;
}

void QuizEngine::startRound(){
    activeTeam = std::nullopt;
    state = GameState::ACTIVE;
}

void QuizEngine::resetRound(){
    state = GameState::IDLE;
    activeTeam = std::nullopt;           
}


bool QuizEngine::handleBuzz(const std::string& teamName){
    if(!teams.contains(teamName)){
        throw TeamNotFoundException("Druzyna o podanej nazwie nie istnieje. ");
    }
    if(state!=GameState::ACTIVE){//przycisk klikniety za wczesnie, albo za pozno
        return false;
    }
    activeTeam= teamName;
    state=GameState::LOCKED;
    return true;
}