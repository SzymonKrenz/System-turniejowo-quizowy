#include <gtest/gtest.h>
#include <memory>
#include "QuizEngine.hpp"
#include "QuizExceptions.hpp"
#include "ScoringStrategy.hpp"

TEST(ScoringStrategyTest, standardStrategyAwardsOnlyPositivePoints) {
    StandardScoringStrategy strategy;
    EXPECT_EQ(strategy.getStrategyName(), "STANDARD");
    EXPECT_EQ(strategy.calculateScoreDelta(200, true), 200);
    EXPECT_EQ(strategy.calculateScoreDelta(200, false), 0);
    EXPECT_THROW(strategy.calculateScoreDelta(0, true), InvalidArgumentException);
    EXPECT_THROW(strategy.calculateScoreDelta(-100, false), InvalidArgumentException);
}

TEST(ScoringStrategyTest, penaltyStrategyDeductsConfiguredPercentage) {
    PenaltyScoringStrategy halfPenalty(50);
    EXPECT_EQ(halfPenalty.getStrategyName(), "PENALTY");
    EXPECT_EQ(halfPenalty.getPenaltyPercent(), 50);
    EXPECT_EQ(halfPenalty.calculateScoreDelta(200, true), 200);
    EXPECT_EQ(halfPenalty.calculateScoreDelta(200, false), -100);

    PenaltyScoringStrategy fullPenalty(100);
    EXPECT_EQ(fullPenalty.calculateScoreDelta(300, false), -300);

    EXPECT_THROW(PenaltyScoringStrategy(-1), InvalidArgumentException);
    EXPECT_THROW(PenaltyScoringStrategy(101), InvalidArgumentException);
    EXPECT_THROW(halfPenalty.calculateScoreDelta(0, false), InvalidArgumentException);
}

TEST(ScoringStrategyTest, quizEnginePolymorphicScoring) {
    QuizEngine engine;
    EXPECT_EQ(engine.getScoringStrategy().getStrategyName(), "STANDARD");

    engine.addTeam("Leliwa");
    EXPECT_EQ(engine.evaluateAnswer("Leliwa", 100, true), 100);
    EXPECT_EQ(engine.evaluateAnswer("Leliwa", 100, false), 0);
    EXPECT_EQ(engine.getTeam("Leliwa").getScore(), 100);

    engine.setScoringStrategy(std::make_unique<PenaltyScoringStrategy>(50));
    EXPECT_EQ(engine.getScoringStrategy().getStrategyName(), "PENALTY");
    EXPECT_EQ(engine.evaluateAnswer("Leliwa", 200, false), -100);
    EXPECT_EQ(engine.getTeam("Leliwa").getScore(), 0);

    EXPECT_THROW(engine.setScoringStrategy(nullptr), InvalidArgumentException);
    EXPECT_THROW(engine.evaluateAnswer("BrakDruzyny", 100, true), TeamNotFoundException);
}
