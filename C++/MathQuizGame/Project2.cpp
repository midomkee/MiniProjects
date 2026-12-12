#include <iostream>
using namespace std;
enum enQuestionsLevel { Easy = 1, Med = 2, Hard = 3, Mix1 = 4 };
enum enOpType { Add = 1, Sub = 2, Mul = 3, Div = 4, Mix = 5 };

struct stGameStatus
{
    short Questions;
    string QuestionsLevel;
    string OpType;
    short RightAnswer = 0;
    short WrongAnswer = 0;

};
struct stQuestions
{ 
    int Num1[10005];
    char Op[10005];
    int Num2[10005];
    int Answer[10005];

};

int ReadHowManyQuestions()
{
    int Questions;
    cout << "How Many Questions do you want to answer ? ";
    cin >> Questions;
    return Questions;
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
enQuestionsLevel ReadQuestionsLevel()
{
    short Ch;
    do
    {
        cout << "\nEnter Questions Level:  [1]:Easy, [2]:Med, [3]:Hard, [4]Mix ? ";
        cin >> Ch;
    } while (Ch < 1 || Ch>4);

    return (enQuestionsLevel)Ch;
}
enOpType ReadOpreationType()
{
    short Ch;
    do
    {
        cout << "\nEnter Operation:  [1]:Add, [2]:Sub, [3]:Mul, [4]Div, [5]Mix ? ";
        cin >> Ch;
    } while (Ch < 1 || Ch>5);

    return (enOpType)Ch;
}
void GenerateQuizzQuestions(stQuestions& Quizz, short QuestionNumber, stGameStatus& Status)
{
        enQuestionsLevel Level = ReadQuestionsLevel();
        enQuestionsLevel Level1 = Level;
        enOpType Op = ReadOpreationType();
        enOpType Op1 = Op;
        int i = 0;
        
        while (i < QuestionNumber) 

        {
            if (Level1 == enQuestionsLevel::Mix1)
            {
                Status.QuestionsLevel = "Mix";

                Level = (enQuestionsLevel)RandomNumber(1, 3);
            }

            if (Level==enQuestionsLevel::Easy)
            {
                if (Status.QuestionsLevel!="Mix")
                {
                    Status.QuestionsLevel = "Easy";
                }
                    Quizz.Num1[i] = RandomNumber(1, 9);
                    Quizz.Num2[i] = RandomNumber(1, 9);
            }
            else if (Level == enQuestionsLevel::Med)
            {
                if (Status.QuestionsLevel != "Mix")
                Status.QuestionsLevel = "Med";
                    Quizz.Num1[i] = RandomNumber(10, 50);
                    Quizz.Num2[i] = RandomNumber(10, 50);
            }
            else if (Level == enQuestionsLevel::Hard)
            {
                if (Status.QuestionsLevel != "Mix")
                Status.QuestionsLevel = "Hard";
                    Quizz.Num1[i] = RandomNumber(50, 100);
                    Quizz.Num2[i] = RandomNumber(50, 100);
            }

            if (Op1 == enOpType::Mix)
            {
                Status.OpType = "Mix";
                Op = (enOpType)RandomNumber(1, 4);
            }

            if (Op == enOpType::Add)
            {
                if (Status.OpType != "Mix")
                Status.OpType = "Add";
                Quizz.Op[i] = '+';
                Quizz.Answer[i] = Quizz.Num1[i] + Quizz.Num2[i];
            }
            else if (Op == enOpType::Div)
            {
                if (Status.OpType != "Mix")

                Status.OpType = "Div";
                Quizz.Answer[i] = Quizz.Num1[i] / Quizz.Num2[i];
                Quizz.Op[i] = '/';
            }
            else if (Op == enOpType::Mul)
            {
                if (Status.OpType != "Mix")

                Status.OpType = "Mul";
                Quizz.Answer[i] = Quizz.Num1[i] * Quizz.Num2[i];
                Quizz.Op[i] = '*';
            }
            else if (Op == enOpType::Sub)
            {
                if (Status.OpType != "Mix")

                Status.OpType = "Sub";
                Quizz.Answer[i] = Quizz.Num1[i] - Quizz.Num2[i];
                Quizz.Op[i] = '-';
            }
            i++;
        }

}
int ReadQuestionsAnswer()
{
    int Answer;
    cin >> Answer;
    return Answer;
}
void CorrectQuestionAnswer(stQuestions& Quizz, short QuestionNumber, int i, stGameStatus& Status)
{
        int UserAnswer = ReadQuestionsAnswer();
        if (UserAnswer == Quizz.Answer[i])
        {
            Status.RightAnswer++;
            system("color 2F");
            cout << "\nRight Answer :-)\n";
        }
        else
        {
            Status.WrongAnswer++;
            system("color 4F");
            cout << "\n\aWrong Answer :-(\n";
            cout << "The right answer is: " << Quizz.Answer[i] << endl;
        }
}
void ShowGameOver(const stGameStatus& Status)
{
    if (Status.RightAnswer > Status.WrongAnswer)
    {
        cout << "\n____________________________________\n";
        cout << "\n     Final Results is PASS :-) \n";
        cout << "\n____________________________________\n";
    }
    else
    {
        cout << "\n____________________________________\n";
        cout << "\n     Final Results is Fail :-( \n";
        cout << "\n____________________________________\n";
    }
}
void FinalResults(stGameStatus GameStatus)
{
    cout << "\nNumber of Qustions: " << GameStatus.Questions << endl;
    cout << "Qustions Level    : " << GameStatus.QuestionsLevel << endl;
    cout << "OpType            : " << GameStatus.OpType << endl;
    cout << "Number of Right Answer: " << GameStatus.RightAnswer << endl;
    cout << "Number of Wrong Answer: " << GameStatus.WrongAnswer << endl;
    cout << "\n____________________________________\n";
}
void ResetScreen()
{
    system("cls");
    system("color 0F");
}
void StartGame()
{
    char ch = 'y';
    do
    {
        ResetScreen();
        stGameStatus GameStatus;
        stQuestions GameQuestions;
        GameStatus.Questions = ReadHowManyQuestions();
        GenerateQuizzQuestions(GameQuestions, GameStatus.Questions, GameStatus);
        for (short i = 1; i <= GameStatus.Questions; i++)
        {
            cout << "\nQuestion [" << i << "/" << GameStatus.Questions << "] \n";
            cout << '\n' << GameQuestions.Num1[i-1] << "\n" << GameQuestions.Num2[i - 1] << " " << GameQuestions.Op[i - 1] << endl;
            cout << "\n________________\n";
            CorrectQuestionAnswer(GameQuestions, GameStatus.Questions, i-1, GameStatus);
        }
        ShowGameOver(GameStatus);
        FinalResults(GameStatus);
        ch = ReadYOrN();
    } while (ch == 'y' || ch == 'Y');
}

int main()
{
    srand((unsigned)time(NULL));
    StartGame();
    return 0;
}