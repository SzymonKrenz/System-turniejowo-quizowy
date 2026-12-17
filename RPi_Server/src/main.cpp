#include <filesystem>
#include <iostream>
#include <memory>
#include <vector>
#include "QuestionBank.hpp"
#include "QuizEngine.hpp"
#include "ScoringStrategy.hpp"

namespace {

std::filesystem::path locateQuestionsFile(const char* argv0, const char* customPath) {
    if (customPath != nullptr) {
        return std::filesystem::path(customPath);
    }
    const std::filesystem::path exeDir =
        (argv0 != nullptr) ? std::filesystem::path(argv0).parent_path() : std::filesystem::path{};

    const std::vector<std::filesystem::path> candidates = {
        exeDir / "data" / "questions.json",
        "data/questions.json",
        "RPi_Server/data/questions.json",
        "../data/questions.json"
    };
    for (const auto& candidate : candidates) {
        if (!candidate.empty() && std::filesystem::exists(candidate)) {
            return candidate;
        }
    }
    return "data/questions.json";
}

} // namespace

int main(int argc, char* argv[]) {
    try {
        const auto questionsPath = locateQuestionsFile(
            argc > 0 ? argv[0] : nullptr,
            argc > 1 ? argv[1] : nullptr
        );

        QuestionBank bank;
        bank.loadFromFile(questionsPath.string());

        QuizEngine engine(std::make_unique<PenaltyScoringStrategy>(50));
        engine.addTeam("Leliwa");
        engine.addTeam("Gryf");
        engine.setTeamConnected("Leliwa", true);
        engine.setTeamConnected("Gryf", true);

        bank.selectQuestion(1);
        const Question& current = bank.getQuestion(1);

        engine.startRound();
        engine.handleBuzz("Leliwa");
        engine.evaluateAnswer("Leliwa", current.points, true);
        engine.resetRound();
        bank.clearCurrentQuestion();

        std::cout << "=== System turniejowo-quizowy (v0.1.0 - silnik domenowy) ===\n";
        std::cout << "Zaladowano pytan: " << bank.size()
                  << " (strategia punktacji: " << engine.getScoringStrategy().getStrategyName() << ")\n";
        std::cout << "Stan gry JSON:\n" << engine.toJson().dump(2) << "\n";
        return 0;
    } catch (const QuizException& ex) {
        std::cerr << "Blad silnika quizowego: " << ex.what() << "\n";
        return 1;
    }
}
