#include <gtest/gtest.h>
#include "QuizEngine.hpp"
#include "QuizExceptions.hpp"

TEST(QuizEngineTest, StartsInIdleWithNoActiveTeam) {
    QuizEngine engine;
    EXPECT_EQ(engine.getState(), GameState::IDLE);
    EXPECT_FALSE(engine.getActiveTeam().has_value());
}
TEST(QuizEngineTest, AddAndRemoveTeam){
    QuizEngine engine;
    engine.addTeam("TeamA");
    EXPECT_TRUE(engine.hasTeam("TeamA"));
    engine.removeTeam("TeamA");
    EXPECT_FALSE(engine.hasTeam("TeamA"));
}
