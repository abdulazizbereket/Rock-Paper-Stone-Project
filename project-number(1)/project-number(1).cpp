#include <iostream>
#include <time.h>
using namespace std;
enum enChoices { Stone = 1, Paper = 2, Scissors = 3 };
enum enWinner { Player = 1, Computer = 2, Draw = 3 };
struct strRoundInfo
{
	short RoundNumber = 0;
	enChoices PlayerChoice;
	enChoices ComputerChoice;
	enWinner Winner;
	string WinnerName = "";
};
struct strGameResult
{
	short NumberOfTheRounds = 0; 
	short PlayerWonTime = 0; 
	short ComputerWonTime = 0;
	short DrawTime = 0; 
	enWinner GameWinner;
	string GameWinnerName = "";
};
short RandomNumber(short From, short To)
{
	short Random;
	Random = rand() % (To - From + 1) + From;
	return Random;
}
short ReadNumberOfTheRound()
{
	short Number;
	do
	{
		cout << "Enter Number Of The Rounds 1 _ 10 : ";
		cin >> Number;
	} while (Number < 1 || Number > 10);
	return Number;
}
enChoices ReadPlayerChoice()
{
	short Choice = 0;
	do
	{
		cout << "Yout Choice Stone [ 1 ] , Paper [ 2 ] , Scissors [ 3 ] : ";
		cin >> Choice;
	} while (Choice <= 0 || Choice > 3);

	return enChoices(Choice);
}
enChoices GetComputerChoice()
{
	return enChoices(RandomNumber(1, 3));
}
enWinner WhoWonTheRound(strRoundInfo Round)
{
	if (Round.PlayerChoice == Round.ComputerChoice)
	{
		return enWinner::Draw;
	}

	switch (Round.ComputerChoice)
	{
	case enChoices::Paper:
		if (Round.PlayerChoice == enChoices::Stone)
		{
			return enWinner::Computer;
		}
		break;

	case enChoices::Stone:
		if (Round.PlayerChoice == enChoices::Scissors)
		{
			return enWinner::Computer;
		}
		break;

	case enChoices::Scissors:
		if (Round.PlayerChoice == enChoices::Paper)
		{
			return enWinner::Computer;
		}
		break;
	}

	return enWinner::Player;
}
string WinnerName(enWinner Winner)
{
	string arr[3] = { "Player" , "Computer" , "No Winner" };
	return arr[Winner - 1];
}
string ChoiceName(enChoices Choice)
{
	string arr[3] = { "Stone" , "Paper" , "Scissors" };
	return arr[Choice - 1];
}
void SetWinnerScreenColor(enWinner Winner)
{
	switch (Winner)
	{
	case enWinner::Player:
		system("color 2F");
		break;

	case enWinner::Computer:
		system("color 4F");
		cout << "\a";
		break;
	case enWinner::Draw:
		system("color 6F");
		break;
	}
}
void PrintRoundResult(strRoundInfo Round)
{
	cout << "\n------------- Round [" << Round.RoundNumber << "] ---------------\n";
	cout << "Player Choice : " << ChoiceName(Round.PlayerChoice) << endl;
	cout << "Computer Choice : " << ChoiceName(Round.ComputerChoice) << endl;
	cout << "Winner Name : " << Round.WinnerName << endl;
	cout << "------------------------------------------" << endl;

	SetWinnerScreenColor(Round.Winner);
}
enWinner WinnerOfGame(short PlayerWonTime, short ComputerWonTime)
{
	if (PlayerWonTime > ComputerWonTime)
	{
		return enWinner::Player;
	}
	else if (ComputerWonTime > PlayerWonTime)
	{
		return enWinner::Computer;
	}
	else
	{
		return enWinner::Draw;
	}
}
strGameResult FillGameResults(short NumberOfTheRounds , short PlayerWonTime , short ComputerWonTime , short DrawTime)
{
	strGameResult GameResults;
	GameResults.NumberOfTheRounds = NumberOfTheRounds;
	GameResults.PlayerWonTime = PlayerWonTime;
	GameResults.ComputerWonTime = ComputerWonTime;
	GameResults.DrawTime = DrawTime;
	GameResults.GameWinner = WinnerOfGame(PlayerWonTime, ComputerWonTime);
	GameResults.GameWinnerName = WinnerName(GameResults.GameWinner);
	return GameResults;
}
strGameResult PlayGame(short NumberOfTheRounds)
{
	short PlayerWonTime = 0, ComputerWonTime = 0, DrawTime = 0;
	strRoundInfo Round;
	for (int GameRound = 1; GameRound <= NumberOfTheRounds; GameRound++)
	{
		Round.RoundNumber = GameRound;
		Round.PlayerChoice = ReadPlayerChoice();
		Round.ComputerChoice = GetComputerChoice();
		Round.Winner = WhoWonTheRound(Round);
		Round.WinnerName = WinnerName(Round.Winner);
		if (Round.Winner == enWinner::Player)
			PlayerWonTime++;
		else if (Round.Winner == enWinner::Computer)
			ComputerWonTime++;
		else
			DrawTime++;
		
		PrintRoundResult(Round);
	}
	return FillGameResults(NumberOfTheRounds , PlayerWonTime , ComputerWonTime ,DrawTime);
}
string Taps(short Num)
{
	string Tap = "";
	for (int i = 1; i < Num; i++)
	{
		Tap = Tap +  "\t";  // Equivalent to Tap = Tap + "\t"
		cout << Tap;
	}
	return Tap;

}
string Space(short Num)
{
	string space = "";
	for (int i = 1; i <= Num; i++)
	{
		space = space + " ";
		cout << space;
	}
	return space;
}
void PrintGameOverScreen()
{
	cout << Taps(2) << "----------------------------------------" << endl;
	cout << Taps(2) << "          + + + Game Over + + +         " << endl;
	cout << Taps(2) << "----------------------------------------\n" << endl;
}
void PrintResultsOfTheGame(strGameResult GameResults)
{
	cout << Taps(2) << "-------------- Game Results ------------------" << endl;
	cout << Taps(2) << Space(3) << "Rounds Number : " << GameResults.NumberOfTheRounds << endl;
	cout << Taps(2) << Space(3) << "Player Won Time : " << GameResults.PlayerWonTime << endl;
	cout << Taps(2) << Space(3) << "Computer Won Time : " << GameResults.ComputerWonTime << endl;
	cout << Taps(2) << Space(3) << "Draw Time : " << GameResults.DrawTime << endl;
	cout << Taps(2) << Space(3) << "Winner Name : " << GameResults.GameWinnerName << endl;

	SetWinnerScreenColor(GameResults.GameWinner);
}
void ResetScreenColor()
{
	system("color 0F");
	system("cls");
}
void StartGame()
{
	string PlayAgain = "";
	do
	{

		ResetScreenColor();
		strGameResult GameResults = PlayGame(ReadNumberOfTheRound());

		PrintGameOverScreen();
		PrintResultsOfTheGame(GameResults);

		cout << endl << "Do You Want To Play Again Y / N : ";
		cin >> PlayAgain;
	} while (PlayAgain == "Y" || PlayAgain == "y");
}
int main()
{
	srand((unsigned)time(NULL));
	StartGame();

}