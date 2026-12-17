#pragma once
#include <string>

class IScoringStrategy {
public:
    virtual ~IScoringStrategy() = default;
    virtual int calculateScoreDelta(int questionPoints, bool correctAnswer) const = 0;
    virtual std::string getStrategyName() const = 0;
};

class StandardScoringStrategy : public IScoringStrategy {
public:
    int calculateScoreDelta(int questionPoints, bool correctAnswer) const override;
    std::string getStrategyName() const override;
};

class PenaltyScoringStrategy : public IScoringStrategy {
private:
    int penaltyPercent;

public:
    explicit PenaltyScoringStrategy(int penaltyPercent = 50);
    int getPenaltyPercent() const;
    int calculateScoreDelta(int questionPoints, bool correctAnswer) const override;
    std::string getStrategyName() const override;
};
