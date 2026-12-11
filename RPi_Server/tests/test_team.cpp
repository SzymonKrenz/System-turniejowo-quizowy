#include <gtest/gtest.h>
#include "Team.hpp"
#include "QuizExceptions.hpp"

TEST(TeamTest, stan_poczatkowy){
    Team team("TestTeam");
    EXPECT_EQ(team.getName(), "TestTeam");
    EXPECT_EQ(team.getScore(), 0);
    EXPECT_FALSE(team.isConnected());
}

TEST(TeamTest, testowanie_punktow){
    Team team("TestTeam");
    team.addPoints(10);
    EXPECT_EQ(team.getScore(), 10);
    team.addPoints(5);
    EXPECT_EQ(team.getScore(), 15);
    team.addPoints(-5);
    EXPECT_EQ(team.getScore(), 10);
    team.resetScore();
    EXPECT_EQ(team.getScore(), 0);
}
TEST(TeamTest, testowanie_polaczenia){
    Team team("TestTeam");
    EXPECT_FALSE(team.isConnected());
    team.setConnected(true);
    EXPECT_TRUE(team.isConnected());
    team.setConnected(false);
    EXPECT_FALSE(team.isConnected());
}
TEST(TeamTest, testowanie_json){
    Team team("TestTeam");
    team.addPoints(20);
    team.setConnected(true);
    nlohmann::json j = team.toJson();
    EXPECT_EQ(j["name"], "TestTeam");
    EXPECT_EQ(j["score"], 20);
    EXPECT_TRUE(j["connected"].get<bool>());
}
TEST(TeamTest, testowanie_wyjatku){
    EXPECT_THROW(Team(""), InvalidArgumentException);
}