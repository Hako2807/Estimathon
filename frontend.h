#pragma once
#include "AnimationWindow.h"
#include "widgets/TextInput.h"
#include "widgets/TextBox.h"
#include "widgets/Button.h"

// TODO: Move everything to correct cpp file

class Window : public TDT4102::AnimationWindow {
    private:
        int xOffset=width()/20;
        int yOffset=height()/20;
        unsigned int inputWidth = 8*xOffset;
        unsigned int inputHeight = 2*yOffset;
        unsigned int titleHeight = 4*yOffset;
        TDT4102::Button submitButton;
        // TDT4102::TextBox titleText;
        TDT4102::TextInput teamInput;
        TDT4102::TextInput questionInput;
        TDT4102::TextInput minInput;
        TDT4102::TextInput maxInput;

        const TDT4102::Color bgColor {0xff013e};
        const TDT4102::Color widgetColor {0xdddddd};
        const TDT4102::Color textColor {0x222222};
        const TDT4102::Color errorColor {0xff0000};

        std::vector<Team> teams;
        std::vector<Question> questions;
        
    public:
        Window(int x=50, int y=50, int width=1024, int height=768, std::string title="Animation Window") : TDT4102::AnimationWindow(x, y, width, height, title),
         submitButton {{static_cast<int>(width/2-4*xOffset), height - 2*yOffset}, inputWidth, inputHeight, "Submit Guess"},
         // titleText {{static_cast<int>(width/2-4*xOffset), yOffset}, inputWidth, titleHeight, "Estimathon!"},
         teamInput {{static_cast<int>(width/2-4*xOffset), 6*yOffset}, inputWidth, inputHeight, "Team id"},
         questionInput {{static_cast<int>(width/2-4*xOffset), 9*yOffset}, inputWidth, inputHeight, "Question id"},
         minInput {{static_cast<int>(width/2-4*xOffset), 12*yOffset}, inputWidth/2, inputHeight, "Min"},
         maxInput {{static_cast<int>(width/2), 12*yOffset}, inputWidth/2, inputHeight, "Max"} 
         {
            this->add(submitButton);
            //this->add(titleText);
            this->add(teamInput);
            this->add(questionInput);
            this->add(minInput);
            this->add(maxInput);
            submitButton.setButtonColorActive(widgetColor);
            // titleText.setBoxColor(widgetColor);
            teamInput.setBoxColor(widgetColor);
            questionInput.setBoxColor(widgetColor);
            minInput.setBoxColor(widgetColor);
            maxInput.setBoxColor(widgetColor);
            // titleText.setTextColor(textColor);

            questionInput.setCallback(std::bind(&Window::questionInpCB, this));
            minInput.setCallback(std::bind(&Window::minInpCB, this));
            maxInput.setCallback(std::bind(&Window::maxInpCB, this));
            teamInput.setCallback(std::bind(&Window::teamInpCB, this));

            submitButton.setCallback(std::bind(&Window::submitGuessCB, this));

            this->setBackgroundColor(bgColor);
            this->draw_text({width/2-4*xOffset, 2*yOffset}, "Estimathon!", textColor, 40);
        };
        void questionInpCB() {
            std::string text = questionInput.getText();
            if(text.find("Question id") != std::string::npos) {
                questionInput.setText(std::string{text.back()});
            }
        }
        void minInpCB() {
            std::string text = minInput.getText();
            if(text.find("Min") != std::string::npos) {
                minInput.setText(std::string{text.back()});
            }
        }
        void maxInpCB() {
            std::string text = maxInput.getText();
            if(text.find("Max") != std::string::npos) {
                maxInput.setText(std::string{text.back()});
            }
        }
        void teamInpCB() {
            std::string text = teamInput.getText();
            if(text.find("Team id") != std::string::npos) {
                teamInput.setText(std::string{text.back()});
            }
        }

        void submitGuessCB() {

            teamInput.setBoxColor(widgetColor);
            questionInput.setBoxColor(widgetColor);
            minInput.setBoxColor(widgetColor);
            maxInput.setBoxColor(widgetColor);

            std::string teamIdText = teamInput.getText();
            std::string questionIdText = questionInput.getText();
            std::string minText = minInput.getText();
            std::string maxText = maxInput.getText();

            bool isError = false;
            int teamId;
            int questionId;
            double minVal;
            double maxVal;


            try {
                teamId = std::stoi(teamIdText);
                teams.at(teamId);
            } catch (...) {
                teamInput.setBoxColor(errorColor);
                isError = true;
                std::cout << "team" << std::endl;
            }
            try {
                questionId = std::stoi(questionIdText);
                questions.at(questionId);
            } catch (...) {
                questionInput.setBoxColor(errorColor);
                isError = true;
                std::cout << "q" << std::endl;
            }
            try {
                minVal = std::stod(minText);
                std::cout << minVal << std::endl;
            } catch (...) {
                minInput.setBoxColor(errorColor);
                isError = true;
                std::cout << "min" << std::endl;
            }
            try {
                maxVal = std::stod(maxText);
            } catch (...) {
                maxInput.setBoxColor(errorColor);
                isError = true;
                std::cout << "max" << std::endl;
            }

            if (!isError){
                Team guessedTeam = teams.at(teamId); 
                Question guessedQuestion = questions.at(questionId);
                Guess guessedGuess {guessedQuestion, guessedTeam, minVal, maxVal};
                
                guessedGuess.writeScoreToFile();

                // Reset text to standard
                questionInput.setText("Question id");
                teamInput.setText("Team id");
                minInput.setText("Min");
                maxInput.setText("Max");
            }
        }

        void readTeams(std::string filepath) {
            std::ifstream file(filepath);
            if (!file.is_open()) {
                throw "Could not open team file!";
            }
            
            std::string teamText;
            int id = 0;

            int numTeams;
            file >> numTeams;

            for(int i = 0; i < numTeams; i++) {
                std::getline(file, teamText);
                
                Team team {id, teamText};
                this->teams.push_back(team);
                id++;
            }

        }

        void getQuestions(std::string filepath) {
            questions = readQuestions(filepath);
        }
};