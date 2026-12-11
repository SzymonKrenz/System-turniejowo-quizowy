#include <iostream>
#include "Team.hpp"
int main(){

    Team leliwa("Leliwa");
    leliwa.addPoints(100);
    nlohmann::json j = leliwa.toJson();
    std::cout << "Druzyna w formacie JSON: " << j.dump() << std::endl;
}