#include <iostream>
using namespace std;
enum enChoices { Stone = 1, Paper = 2, Scissors = 3};
enum enWinner { NoWinner = 0, Player = 1, Computer = 2 };

struct stGameResults
{
    short GameRounds;
    short PlayerWons = 0;
    short ComputerWons = 0;
    short DrawTimes = 0;
    
};
struct stRoundResults
{
    enChoices PlayerChoice;
    enChoices ComputerChoice;
};

short ReadHowManyRounds()
{
    short Rounds;
    do
    {
        cout << "How Many Rounds 1 to 10 ?\n";
        cin >> Rounds;
    } while (Rounds < 1 || Rounds>10);
    return Rounds;
}
int RandomNumber(int From, int To)
{
    int randNum = rand() % (To - From + 1) + From;
    return randNum;
}
char ReadYOrN()
{
    char Ch;
    do
    {
        cout << "Do you want to play again? Y/N? ";
        cin >> Ch;
    } while (Ch != 'y' && Ch != 'Y' && Ch != 'n' && Ch != 'N');
    return Ch;
}
enChoices ReadPlayerChoice()
{
    short Ch;
    do
    {
        cout << "\nYour choice:  [1]:Stone, [2]:Paper, [3]:Scissors ? ";
        cin >> Ch;
    } while (Ch < 1 || Ch>3);
    
    return (enChoices)Ch;
    
}
enChoices ComputerChoice()
{
    return (enChoices)RandomNumber(1, 3);
    
}
enWinner CheckRoundWinner(stRoundResults RoundResults)
{
    if ((RoundResults.PlayerChoice == enChoices::Paper && RoundResults.ComputerChoice == enChoices::Stone) || (RoundResults.PlayerChoice == enChoices::Scissors && RoundResults.ComputerChoice == enChoices::Paper) || (RoundResults.PlayerChoice == enChoices::Stone && RoundResults.ComputerChoice == enChoices::Scissors))
    {
        return enWinner::Player;
    }
    else if(RoundResults.PlayerChoice==RoundResults.ComputerChoice)
    {
        return enWinner::NoWinner;
    }
    return enWinner::Computer;
}

void ShowRoundResults(stRoundResults RoundResults, stGameResults &GameResults)
{
    if (RoundResults.PlayerChoice == enChoices::Paper)
    {
        cout << "\nPlayer1 Choice: Paper\n";
    }
    else if (RoundResults.PlayerChoice == enChoices::Scissors)
    {
        cout << "\nPlayer1 Choice: Scissors\n";
    }
    else
    {
        cout << "\nPlayer1 Choice: Stone\n";
    }
    if (RoundResults.ComputerChoice == enChoices::Paper)
    {
        cout << "Computer Choice: Paper\n";
    }
    else if (RoundResults.ComputerChoice == enChoices::Scissors)
    {
        cout << "Computer Choice: Scissors\n";
    }
    else if (RoundResults.ComputerChoice == enChoices::Stone)
    {
        cout << "Computer Choice: Stone\n";
    }
    if (CheckRoundWinner(RoundResults) == enWinner::Player)
    {
        GameResults.PlayerWons++;
        system("color 2F");
        cout << "Round Winner\t: [Player]\n";
    }
    else if (CheckRoundWinner(RoundResults) == enWinner::Computer)
    {
        GameResults.ComputerWons++;
        system("color 4F");
        cout << "\aRound Winner\t: [Computer]\n";
    }
    else
    {
        GameResults.DrawTimes++;
        system("color 6F");
        cout << "Round Winner\t: [No Winner]\n";
    }

}
void ShowGameOver()
{
    cout << "\n___________________________________________________________________________________\n";
    cout << "\n______________________________+++ G a m e O v e r +++______________________________\n";
    cout << "\n___________________________________________________________________________________\n";

}
void ShowGameResults(stGameResults GameResults)
{
    ShowGameOver();
    cout << "\n_________________________________[ Game Results ]__________________________________\n";
    cout << "\nGame Rounds         : " << GameResults.GameRounds<<endl;
    cout << "\nPlayer1 won times   : " << GameResults.PlayerWons << endl;
    cout << "\nComputer won times  : " << GameResults.ComputerWons << endl;
    cout << "\nDraw times          : " << GameResults.DrawTimes << endl;
    if (GameResults.ComputerWons > GameResults.PlayerWons)
    {
        cout << "\nFinal Winner        : "<<"Computer" << endl;
    }
    else if (GameResults.ComputerWons < GameResults.PlayerWons)
    {
        cout << "\nFinal Winner        : " << "Player1" << endl;
    }
    else
    {
        cout << "\nFinal Winner        : " << "No Winner" << endl;
    }
    cout << "\n___________________________________________________________________________________\n";
}
void ResetScreen()
{
    system("cls");
    system("color 0F");
}
void StartGame()
{
    char ch ='y';
    do
    {
        ResetScreen();
        stRoundResults RoundResult;
        stGameResults GameResults;
        GameResults.GameRounds = ReadHowManyRounds();
        for (short i = 1; i <= GameResults.GameRounds; i++)
        {
            cout << "\nRound [" << i << "] begins:\n";
            RoundResult.PlayerChoice = ReadPlayerChoice();
            RoundResult.ComputerChoice = ComputerChoice();
            cout << "\n_______________Round [" << i << "]_______________\n";
            ShowRoundResults(RoundResult,GameResults);
            cout << "\n______________________________________\n";
        }
        ShowGameResults(GameResults);
        ch = ReadYOrN();
    } while (ch == 'y' || ch == 'Y');
}

int main()
{
    srand((unsigned)time(NULL));
    StartGame();
    return 0;
}