#include <iostream>
#include "backend.h"
#include "frontend.h"
#include "widgets/Button.h"
// C++ programs start by executing the function main


void callbackFunction() {
    std::cout << "This is printed when this function is executed." << std::endl;
}

int main() {
	Window win1 {};
	win1.readTeams("teams.txt");
	win1.getQuestions("questions.txt");
	TDT4102::AnimationWindow win2 {200, 200, 500, 500, "Scoreboard"};
	while (true) {
		win2.next_frame();
		win1.next_frame();
	}
    return 0;
}

//------------------------------------------------------------------------------
