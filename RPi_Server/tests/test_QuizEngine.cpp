#include <gtest/gtest.h>
#include "QuizEngine.hpp"
#include "QuizExceptions.hpp"

TEST(QuizEngineTest, startsInIdleWithNoActiveTeam) {
    QuizEngine engine;
    EXPECT_EQ(engine.getState(), GameState::IDLE);
    EXPECT_FALSE(engine.getActiveTeam().has_value());
}
TEST(QuizEngineTest, addAndRemoveTeam){
    QuizEngine engine;
    engine.addTeam("TeamA");
    EXPECT_TRUE(engine.hasTeam("TeamA"));
    engine.removeTeam("TeamA");
    EXPECT_FALSE(engine.hasTeam("TeamA"));
}
TEST(QuizEngineTest, duplicateTeamException){
    QuizEngine engine;
    engine.addTeam("TeamA");
    EXPECT_TRUE(engine.hasTeam("TeamA"));
    EXPECT_THROW(engine.addTeam("TeamA"), DuplicateTeamException);
}
TEST(QuizEngineTest, teamNotFoundException){
    QuizEngine engine;
    EXPECT_THROW(engine.getTeam("nie ma takiej"), TeamNotFoundException);
    EXPECT_THROW(engine.removeTeam("nie usune druzyny ktorej nie ma"), TeamNotFoundException);
    EXPECT_THROW(engine.setTeamConnected("nie polacze druzyny ktorej nie ma", true), TeamNotFoundException);
    EXPECT_THROW(engine.addPoints("nie dodam punktow do druzyny ktorej nie ma", 10), TeamNotFoundException);
    EXPECT_THROW(engine.handleBuzz("nie obsluze przycisku druzyny ktorej nie ma"), TeamNotFoundException);
}
TEST(QuizEngineTest, stateMachineTransitions){
    QuizEngine engine;
    engine.addTeam("TeamA");
    engine.addTeam("TeamB");
    EXPECT_FALSE(engine.handleBuzz("TeamA"));
    EXPECT_FALSE(engine.getActiveTeam().has_value());
    EXPECT_EQ(engine.getState(), GameState::IDLE);
    engine.startRound();
    EXPECT_EQ(engine.getState(), GameState::ACTIVE);
    EXPECT_TRUE(engine.handleBuzz("TeamA"));
    EXPECT_EQ(engine.getState(), GameState::LOCKED);
    EXPECT_EQ(engine.getActiveTeam().value(), "TeamA");
    EXPECT_FALSE(engine.handleBuzz("TeamB"));
    EXPECT_EQ(engine.getState(), GameState::LOCKED);
    EXPECT_EQ(engine.getActiveTeam().value(), "TeamA");
    engine.resetRound();
    EXPECT_EQ(engine.getState(), GameState::IDLE);
    EXPECT_FALSE(engine.getActiveTeam().has_value());
    engine.startRound();
    EXPECT_EQ(engine.getState(), GameState::ACTIVE);
    EXPECT_TRUE(engine.handleBuzz("TeamB"));
    EXPECT_EQ(engine.getState(), GameState::LOCKED);
    engine.removeTeam("TeamB");
    EXPECT_EQ(engine.getState(), GameState::IDLE);
    EXPECT_FALSE(engine.getActiveTeam().has_value());
    engine.addTeam("TeamB");
    engine.startRound();
    EXPECT_EQ(engine.getState(), GameState::ACTIVE);
    EXPECT_TRUE(engine.handleBuzz("TeamB"));
    engine.removeTeam("TeamA");
    EXPECT_EQ(engine.getState(), GameState::LOCKED);
    EXPECT_EQ(engine.getActiveTeam().value(), "TeamB");
}

TEST(QuizEngineTest, jsonSerialization){
    QuizEngine engine;
    engine.addTeam("TeamA");
    engine.addTeam("TeamB");
    engine.startRound();
    engine.handleBuzz("TeamA");
    nlohmann::json j = engine.toJson();
    EXPECT_FALSE(j.is_null());
    EXPECT_EQ(j["state"], "LOCKED");
    EXPECT_EQ(j["activeTeam"], "TeamA");
    ASSERT_EQ(j["teams"].size(), 2);
    EXPECT_EQ(j["teams"][0]["name"], "TeamA");
    EXPECT_EQ(j["teams"][1]["name"], "TeamB");
}
TEST(QuizEngineTest, addPoints){
    QuizEngine engine;
    engine.addTeam("TeamA");
    engine.addPoints("TeamA", 10);
    EXPECT_EQ(engine.getTeam("TeamA").getScore(), 10);
    engine.addPoints("TeamA", 5);   
    EXPECT_EQ(engine.getTeam("TeamA").getScore(), 15);
    engine.addPoints("TeamA", -5);
    EXPECT_EQ(engine.getTeam("TeamA").getScore(), 10);
}

TEST(QuizEngineTest, setTeamConnected){
    QuizEngine engine;
    engine.addTeam("TeamA");
    EXPECT_FALSE(engine.getTeam("TeamA").isConnected());
    engine.setTeamConnected("TeamA", true);
    EXPECT_TRUE(engine.getTeam("TeamA").isConnected());
    engine.setTeamConnected("TeamA", false);
    EXPECT_FALSE(engine.getTeam("TeamA").isConnected());
}

TEST(QuizEngineTest, getTeam){
    QuizEngine engine;
    engine.addTeam("TeamA");
    const Team& team = engine.getTeam("TeamA");
    EXPECT_EQ(team.getName(), "TeamA");
    EXPECT_EQ(team.getScore(), 0);
    EXPECT_FALSE(team.isConnected());
}