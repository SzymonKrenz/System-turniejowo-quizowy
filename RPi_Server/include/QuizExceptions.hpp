#pragma once
#include <stdexcept>

class QuizException : public std::runtime_error {
public: using std::runtime_error::runtime_error;
};

class TeamNotFoundException : public QuizException {
public: using QuizException::QuizException;
};

class QuestionStateException : public QuizException {
public: using QuizException::QuizException;
};

class DataLoadException : public QuizException {
public: using QuizException::QuizException;
};

class InvalidArgumentException : public QuizException {
public: using QuizException::QuizException;
};

class DuplicateTeamException : public QuizException{
    public: using QuizException::QuizException;
};

class QuestionNotFoundException : public std::runtime_error {
public:
    using std::runtime_error::runtime_error;
};

class InvalidQuestionDataException : public std::runtime_error {
public:
    using std::runtime_error::runtime_error;
};