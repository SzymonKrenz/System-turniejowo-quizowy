#pragma once

#include <cstddef>
#include <map>
#include <optional>
#include <string>
#include <nlohmann/json.hpp>

struct Question {
    int id;
    std::string category;
    std::string text;
    std::string answer;
    int points;
    bool used = false;
    std::optional<std::string> image;

    nlohmann::json toBoardJson() const;
    nlohmann::json toPublicJson() const;
    nlohmann::json toHostJson() const;
};

class QuestionBank {
public:
    void loadFromJson(const nlohmann::json& j);
    void loadFromFile(const std::string& filePath);

    void selectQuestion(int id);
    void clearCurrentQuestion();
    void resetUsedFlags();

    bool hasQuestion(int id) const;
    const Question& getQuestion(int id) const;
    std::optional<int> getCurrentQuestionId() const;
    std::size_t size() const;

    nlohmann::json toPublicJson() const;
    nlohmann::json toHostJson() const;

private:
    std::map<int, Question> questions;
    std::optional<int> currentQuestionId;
};