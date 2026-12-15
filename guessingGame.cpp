#include <iostream>

using namespace std;

int main(){
  int targetNum = 0;
  int currentGuess = 0;
  int guesses = 0;
  char userInput = 'y';
  char guessPrompt[40] = "Guess (0-100): ";
  char winPrompt[40] = "You guessed it! Guesses: ";
  char continuePrompt[40] = "Continue Playing? (y/n)";
  srand(time(NULL));

  do{
    guesses = 0;
    targetNum = rand()%101;

    do{
      cout << guessPrompt;
      cin >> currentGuess;
      guesses++;
    }while(currentGuess != targetNum);
    cout << winPrompt << guesses << endl;
    cout << continuePrompt;
    cin >> userInput;
  }while(userInput == 'y');
  return 0;
}
