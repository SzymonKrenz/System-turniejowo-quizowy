#include "QuizEngine.hpp"
#include "QuizExceptions.hpp"


GameState  QuizEngine::getState() const{
    return state;
}



nlohmann::json QuizEngine::toJson() const{




}
bool QuizEngine::hasTeam(const std::string& teamName) const{




}

const Team& QuizEngine::getTeam(const std::string& teamName) const{



}


const std::optional<std::string>& QuizEngine::getActiveTeam() const{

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

void QuizEngine::startRound(){
    activeTeam = std::nullopt;
    state = GameState::ACTIVE;
}

void QuizEngine::resetRound(){
    state = GameState::IDLE;
    activeTeam = std::nullopt;           
}


bool QuizEngine::handleBuzz(const std::string& teamName){

}