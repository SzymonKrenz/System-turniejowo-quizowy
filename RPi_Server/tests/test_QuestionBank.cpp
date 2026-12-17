#include <gtest/gtest.h>
#include "QuestionBank.hpp"
#include "QuizExceptions.hpp"

namespace {

nlohmann::json sampleQuestions() {
    return nlohmann::json::array({
        {
            {"id", 1},
            {"category", "Biologia"},
            {"points", 100},
            {"text", "Elektrownia komorki"},
            {"answer", "MITOCHONDRIA"}
        },
        {
            {"id", 2},
            {"category", "Chemia"},
            {"points", 200},
            {"text", "Co to?"},
            {"answer", "D-GLUKOZA"},
            {"image", "images/d_glukoza.png"}
        }
    });
}

}

TEST(QuestionBankTest, loadsValidJson) {
    QuestionBank bank;
    bank.loadFromJson(sampleQuestions());

    EXPECT_EQ(bank.size(), 2);
    EXPECT_TRUE(bank.hasQuestion(1));
    EXPECT_TRUE(bank.hasQuestion(2));
    EXPECT_FALSE(bank.getCurrentQuestionId().has_value());

    const Question& q1 = bank.getQuestion(1);
    EXPECT_EQ(q1.category, "Biologia");
    EXPECT_EQ(q1.points, 100);
    EXPECT_EQ(q1.answer, "MITOCHONDRIA");
    EXPECT_FALSE(q1.used);
    EXPECT_FALSE(q1.image.has_value());

    const Question& q2 = bank.getQuestion(2);
    ASSERT_TRUE(q2.image.has_value());
    EXPECT_EQ(q2.image.value(), "images/d_glukoza.png");
}

TEST(QuestionBankTest, rejectsInvalidJson) {
    QuestionBank bank;

    EXPECT_THROW(bank.loadFromJson(nlohmann::json::object()), InvalidQuestionDataException);
    EXPECT_THROW(bank.loadFromJson(nlohmann::json::array({{{"id", 1}}})), InvalidQuestionDataException);

    nlohmann::json duplicate = nlohmann::json::array({
        {{"id", 1}, {"category", "A"}, {"points", 100}, {"text", "T1"}, {"answer", "O1"}},
        {{"id", 1}, {"category", "B"}, {"points", 200}, {"text", "T2"}, {"answer", "O2"}}
    });
    EXPECT_THROW(bank.loadFromJson(duplicate), InvalidQuestionDataException);

    nlohmann::json emptyAnswer = nlohmann::json::array({
        {{"id", 1}, {"category", "A"}, {"points", 100}, {"text", "T1"}, {"answer", ""}}
    });
    EXPECT_THROW(bank.loadFromJson(emptyAnswer), InvalidQuestionDataException);

    nlohmann::json nonPositivePoints = nlohmann::json::array({
        {{"id", 1}, {"category", "A"}, {"points", 0}, {"text", "T1"}, {"answer", "O1"}}
    });
    EXPECT_THROW(bank.loadFromJson(nonPositivePoints), InvalidQuestionDataException);

    nlohmann::json negativePoints = nlohmann::json::array({
        {{"id", 1}, {"category", "A"}, {"points", -50}, {"text", "T1"}, {"answer", "O1"}}
    });
    EXPECT_THROW(bank.loadFromJson(negativePoints), InvalidQuestionDataException);

    EXPECT_THROW(bank.loadFromFile("nie_istnieje.json"), InvalidQuestionDataException);
}

TEST(QuestionBankTest, selectClearAndResetQuestions) {
    QuestionBank bank;
    bank.loadFromJson(sampleQuestions());

    bank.selectQuestion(1);
    ASSERT_TRUE(bank.getCurrentQuestionId().has_value());
    EXPECT_EQ(bank.getCurrentQuestionId().value(), 1);
    EXPECT_TRUE(bank.getQuestion(1).used);
    EXPECT_FALSE(bank.getQuestion(2).used);

    bank.clearCurrentQuestion();
    EXPECT_FALSE(bank.getCurrentQuestionId().has_value());
    EXPECT_TRUE(bank.getQuestion(1).used);
    EXPECT_THROW(bank.selectQuestion(1), QuestionStateException);

    bank.resetUsedFlags();
    EXPECT_FALSE(bank.getQuestion(1).used);
    EXPECT_FALSE(bank.getCurrentQuestionId().has_value());
    EXPECT_NO_THROW(bank.selectQuestion(1));

    EXPECT_THROW(bank.selectQuestion(999), QuestionNotFoundException);
    EXPECT_THROW(bank.getQuestion(999), QuestionNotFoundException);
}

TEST(QuestionBankTest, answersAreOnlyVisibleToHost) {
    QuestionBank bank;
    bank.loadFromJson(sampleQuestions());
    bank.selectQuestion(2);

    nlohmann::json pub = bank.toPublicJson();
    ASSERT_TRUE(pub.contains("currentQuestion"));
    ASSERT_FALSE(pub["currentQuestion"].is_null());
    EXPECT_EQ(pub["currentQuestion"]["text"], "Co to?");
    EXPECT_EQ(pub["currentQuestion"]["image"], "images/d_glukoza.png");
    EXPECT_FALSE(pub["currentQuestion"].contains("answer"));

    ASSERT_EQ(pub["board"].size(), 2);
    EXPECT_FALSE(pub["board"][0].contains("answer"));
    EXPECT_FALSE(pub["board"][0].contains("text"));
    EXPECT_FALSE(pub["board"][1].contains("answer"));
    EXPECT_TRUE(pub["board"][1]["used"].get<bool>());

    nlohmann::json host = bank.toHostJson();
    EXPECT_EQ(host["currentQuestionId"], 2);
    ASSERT_FALSE(host["currentQuestion"].is_null());
    EXPECT_EQ(host["currentQuestion"]["answer"], "D-GLUKOZA");
    ASSERT_EQ(host["questions"].size(), 2);
    EXPECT_EQ(host["questions"][0]["answer"], "MITOCHONDRIA");
    EXPECT_EQ(host["questions"][1]["answer"], "D-GLUKOZA");
}