#include "backend.h"

void Team::updateScore() {
    int numCorrect = 0;
    int sumGoodIntervals = 0;
    for (double value : this->pointsPerQuestion) {
        if (value > 0) {
            numCorrect++;
        }
        sumGoodIntervals += value;
    }

    this->totalScore = (10+sumGoodIntervals)*pow(2, 13-numCorrect);
}

bool Guess::isCorrect() {
    return this->guessMin <= this->question.correctAnswer && this->question.correctAnswer <= this->guessMax;
};

int Guess::getScore() {
    return static_cast<int>(this->guessMax / this->guessMin);
}

std::vector<Question> readQuestions(std::string filepath) {

    std::ifstream file(filepath);
    if (!file.is_open()) {
        throw "Could not open question file!";
    }
    std::vector<Question> questions;

    std::string questionText;
    double correctAnswer;
    int id = 0;

    int numQuestions;
    file >> numQuestions;

    for(int i = 0; i < numQuestions; i++) {
        std::getline(file, questionText, '?');
        file >> correctAnswer;
        
        Question question {id, questionText+"?", correctAnswer};
        questions.push_back(question);
        id++;
    }

    return questions;
}

void Guess::writeScoreToFile() {
    
}