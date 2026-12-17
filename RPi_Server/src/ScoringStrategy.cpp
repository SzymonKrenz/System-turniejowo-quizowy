#include "ScoringStrategy.hpp"
#include "QuizExceptions.hpp"

int StandardScoringStrategy::calculateScoreDelta(int questionPoints, bool correctAnswer) const {
    if (questionPoints <= 0) {
        throw InvalidArgumentException("Wartosc punktowa pytania musi byc dodatnia.");
    }
    return correctAnswer ? questionPoints : 0;
}

std::string StandardScoringStrategy::getStrategyName() const {
    return "STANDARD";
}

PenaltyScoringStrategy::PenaltyScoringStrategy(int penaltyPercent)
    : penaltyPercent(penaltyPercent) {
    if (penaltyPercent < 0 || penaltyPercent > 100) {
        throw InvalidArgumentException("Procent kary musi miescic sie w przedziale 0..100.");
    }
}

int PenaltyScoringStrategy::getPenaltyPercent() const {
    return penaltyPercent;
}

int PenaltyScoringStrategy::calculateScoreDelta(int questionPoints, bool correctAnswer) const {
    if (questionPoints <= 0) {
        throw InvalidArgumentException("Wartosc punktowa pytania musi byc dodatnia.");
    }
    if (correctAnswer) {
        return questionPoints;
    }
    return -(questionPoints * penaltyPercent) / 100;
}

std::string PenaltyScoringStrategy::getStrategyName() const {
    return "PENALTY";
}
