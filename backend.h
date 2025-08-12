#pragma once
#include <string>
#include <vector>
#include <iostream>
#include <fstream>

struct Question {
    int id;
    std::string question;

    double correctAnswer;
    Question(int id, std::string quesstionText, double correctAnswer) : id {id}, question {quesstionText}, correctAnswer {correctAnswer} {};
};

struct Team {
    int id;
    std::string name;
    double totalScore;
    std::vector<double> pointsPerQuestion;
    Team(int id, std::string name) : id {id}, name {name} {};
    int answersRemaining;
    void updateScore();
};

class Guess {
        Question question;
        Team team;
        double guessMin;
        double guessMax;
        const std::string filepath = "scores.csv";
    public:
        Guess(Question question, Team team, double min, double max) : question {question}, team {team}, guessMin {min}, guessMax {max}{};
        bool isCorrect();
        int getScore();
        void writeScoreToFile();
};

std::vector<Question> readQuestions(std::string filepath);