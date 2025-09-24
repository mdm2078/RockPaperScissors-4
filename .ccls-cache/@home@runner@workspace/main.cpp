#include <iostream>
#include <string>
#include <random>
using namespace std;

string getPlayerChoice() {
    string choice;
    while (true) {
        cout << "Enter rock, paper, scissors, or quit: ";
        cin >> choice;
        if (choice == "rock" || choice == "paper" || choice == "scissors" || choice == "quit")
            return choice;
        cout << "Invalid choice. Try again.\n";
    }
}

int getComputerChoice() {
    random_device rd;
    uniform_int_distribution<int> dist(1, 3);
    return dist(rd); // 1=rock, 2=paper, 3=scissors
}

string determineWinner(int comp, string player) {
    string compChoice = (comp == 1 ? "rock" : (comp == 2 ? "paper" : "scissors"));
    cout << "Computer chose: " << compChoice << endl;

    if (player == compChoice) return "draw";
    if ((player == "rock" && comp == 3) ||
        (player == "scissors" && comp == 2) ||
        (player == "paper" && comp == 1))
        return "human";
    return "computer";
}

void updateScores(string winner, int &humanScore, int &compScore) {
    if (winner == "human") humanScore++;
    else if (winner == "computer") compScore++;
}

void displayFinalResult(int humanScore, int compScore) {
    cout << "\nFinal Score - Human: " << humanScore << ", Computer: " << compScore << endl;
    if (humanScore > compScore) cout << "You win the tournament!\n";
    else if (compScore > humanScore) cout << "Computer wins the tournament!\n";
    else cout << "The tournament ends in a draw.\n";
}

int main() {
    int humanScore = 0, compScore = 0;
    while (true) {
        string player = getPlayerChoice();
        if (player == "quit") break;
        int comp = getComputerChoice();
        string winner = determineWinner(comp, player);
        if (winner != "draw") cout << winner << " wins this round!\n";
        else cout << "Round is a draw.\n";
        updateScores(winner, humanScore, compScore);
    }
    displayFinalResult(humanScore, compScore);
    return 0;
}