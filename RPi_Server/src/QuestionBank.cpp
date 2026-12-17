#include "QuestionBank.hpp"
#include "QuizExceptions.hpp"

#include <fstream>

nlohmann::json Question::toBoardJson() const {
    return {
        {"id", id},
        {"category", category},
        {"points", points},
        {"used", used}
    };
}

nlohmann::json Question::toPublicJson() const {
    return {
        {"id", id},
        {"category", category},
        {"text", text},
        {"points", points},
        {"image", image.has_value() ? nlohmann::json(*image) : nlohmann::json(nullptr)}
    };
}

nlohmann::json Question::toHostJson() const {
    return {
        {"id", id},
        {"category", category},
        {"text", text},
        {"answer", answer},
        {"points", points},
        {"used", used},
        {"image", image.has_value() ? nlohmann::json(*image) : nlohmann::json(nullptr)}
    };
}

void QuestionBank::loadFromJson(const nlohmann::json& j) {
    if (!j.is_array()) {
        throw InvalidQuestionDataException("Questions JSON must be an array");
    }

    std::map<int, Question> loaded;

    for (const auto& item : j) {
        if (!item.is_object()) {
            throw InvalidQuestionDataException("Each question must be a JSON object");
        }

        if (!item.contains("id") || !item.contains("category") ||
            !item.contains("text") || !item.contains("answer") ||
            !item.contains("points")) {
            throw InvalidQuestionDataException("Missing required question fields");
        }

        Question q;
        try {
            q.id = item.at("id").get<int>();
            q.category = item.at("category").get<std::string>();
            q.text = item.at("text").get<std::string>();
            q.answer = item.at("answer").get<std::string>();
            q.points = item.at("points").get<int>();

            if (item.contains("image") && !item.at("image").is_null()) {
                std::string img = item.at("image").get<std::string>();
                if (!img.empty()) {
                    q.image = std::move(img);
                }
            }
        } catch (const nlohmann::json::exception& e) {
            throw InvalidQuestionDataException(std::string("Invalid question field type: ") + e.what());
        }

        if (q.category.empty() || q.text.empty() || q.answer.empty()) {
            throw InvalidQuestionDataException("Category, text, and answer cannot be empty");
        }

        if (q.points <= 0) {
            throw InvalidQuestionDataException("Question points must be positive");
        }

        if (loaded.contains(q.id)) {
            throw InvalidQuestionDataException("Duplicate question ID: " + std::to_string(q.id));
        }

        loaded.emplace(q.id, std::move(q));
    }

    questions = std::move(loaded);
    currentQuestionId = std::nullopt;
}

void QuestionBank::loadFromFile(const std::string& filePath) {
    std::ifstream file(filePath);
    if (!file.is_open()) {
        throw InvalidQuestionDataException("Cannot open questions file: " + filePath);
    }

    nlohmann::json j;
    try {
        file >> j;
    } catch (const nlohmann::json::parse_error& e) {
        throw InvalidQuestionDataException(std::string("JSON parse error: ") + e.what());
    }

    loadFromJson(j);
}

void QuestionBank::selectQuestion(int id) {
    auto it = questions.find(id);
    if (it == questions.end()) {
        throw QuestionNotFoundException("Question not found: " + std::to_string(id));
    }
    if (it->second.used) {
        throw QuestionStateException("Question already used: " + std::to_string(id));
    }

    currentQuestionId = id;
    it->second.used = true;
}

void QuestionBank::clearCurrentQuestion() {
    currentQuestionId = std::nullopt;
}

void QuestionBank::resetUsedFlags() {
    for (auto& entry : questions) {
        entry.second.used = false;
    }
    currentQuestionId = std::nullopt;
}

bool QuestionBank::hasQuestion(int id) const {
    return questions.contains(id);
}

const Question& QuestionBank::getQuestion(int id) const {
    auto it = questions.find(id);
    if (it == questions.end()) {
        throw QuestionNotFoundException("Question not found: " + std::to_string(id));
    }
    return it->second;
}

std::optional<int> QuestionBank::getCurrentQuestionId() const {
    return currentQuestionId;
}

std::size_t QuestionBank::size() const {
    return questions.size();
}

nlohmann::json QuestionBank::toPublicJson() const {
    nlohmann::json current = nullptr;
    if (currentQuestionId.has_value()) {
        current = questions.at(*currentQuestionId).toPublicJson();
    }

    nlohmann::json board = nlohmann::json::array();
    for (const auto& entry : questions) {
        board.push_back(entry.second.toBoardJson());
    }

    return {
        {"currentQuestion", current},
        {"board", board}
    };
}

nlohmann::json QuestionBank::toHostJson() const {
    nlohmann::json current = nullptr;
    if (currentQuestionId.has_value()) {
        current = questions.at(*currentQuestionId).toHostJson();
    }

    nlohmann::json list = nlohmann::json::array();
    for (const auto& entry : questions) {
        list.push_back(entry.second.toHostJson());
    }

    return {
        {"currentQuestionId", currentQuestionId.has_value() ? nlohmann::json(*currentQuestionId) : nlohmann::json(nullptr)},
        {"currentQuestion", current},
        {"questions", list}
    };
}