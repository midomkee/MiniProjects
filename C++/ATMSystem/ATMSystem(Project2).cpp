#include <iostream>
#include <iomanip>
#include <fstream>
#include <string>
#include <vector>
#include "Inputs.h"
using namespace std;

const string ClientsFileName = "Clients.txt";

struct stClient
{
	string AccountNumber;
	string PinCode;
	string Name;
	string Phone;
	double AccountBalance;
};

void ShowATMMainMenue(string AccountNumber);
bool FindClient(string FileName, string AccountNumber, stClient& EmptyClient, string delim = "#//#");
void Login();

stClient ReadClientInfo()
{
	stClient Client;
	cout << "\nEnter Account Number? ";
	cin >> Client.AccountNumber;
	cout << "\nEnter PinCode? ";
	cin >> Client.PinCode;
	return Client;
}

string ClientStructToLine(stClient Client, string delim = "#//#")
{
	string Line = "";
	Line += Client.AccountNumber + delim;
	Line += Client.PinCode + delim;
	Line += Client.Name + delim;
	Line += Client.Phone + delim;
	Line += to_string(Client.AccountBalance);
	return Line;
}

vector <string> SplitString(string S1, string delim = "#//#")
{
	long long pos = 0;
	string Word;
	vector <string> Words;
	while ((pos = S1.find(delim)) != std::string::npos)
	{
		Word = S1.substr(0, pos);
		if (Word != "")
		{
			Words.push_back(Word);
		}
		S1.erase(0, pos + delim.length());
	}
	if (S1 != "")
	{
		Words.push_back(S1);
	}
	return Words;
}

stClient ConvertLineToRecord(string Line, string delim = "#//#")
{
	stClient Client;
	vector<string> vSepratedLine = SplitString(Line, delim);
	Client.AccountNumber = vSepratedLine[0];
	Client.PinCode = vSepratedLine[1];
	Client.Name = vSepratedLine[2];
	Client.Phone = vSepratedLine[3];
	Client.AccountBalance = stod(vSepratedLine[4]);
	return Client;
}

vector<stClient> ReadClientsFromFile(string FileName, string delim = "#//#")
{
	fstream MyFile;
	vector <stClient> Clients;

	MyFile.open(FileName, ios::in);
	if (MyFile.is_open())
	{
		string Line;
		stClient Client;
		while (getline(MyFile, Line))
		{
			if (Line != "")
			{
				Client = ConvertLineToRecord(Line, delim);
				Clients.push_back(Client);
			}
		}
		MyFile.close();
	}
	return Clients;
}

void AddClientsAfterUpdate(string FileName, vector <stClient> Clients, string delim = "#//#")
{
	fstream MyFile;
	MyFile.open(FileName, ios::out);
	MyFile.close();
	MyFile.open(FileName, ios::out | ios::app);
	for (auto& Client : Clients)
	{
		string ClientLine = ClientStructToLine(Client);
		if (MyFile.is_open())
		{
			MyFile << ClientLine << endl;
		}
	}
	MyFile.close();
}

void AddDataLineToFile(string FileName, string ClientLine)
{
	fstream MyFile;
	MyFile.open(FileName, ios::out | ios::app);
	if (MyFile.is_open())
	{
		MyFile << ClientLine << endl;
		MyFile.close();
	}
}

bool FindClient(string FileName, string AccountNumber, stClient& EmptyClient, string delim)
{
	vector<stClient> Clients = ReadClientsFromFile(FileName, delim);
	for (auto& Client : Clients)
	{
		if (Client.AccountNumber == AccountNumber)
		{
			EmptyClient = Client;
			return true;
		}
	}
	return false;
}

void GoBackToATMMainMenue(string AccountNumber)
{
	cout << "\n\nPress any key to go back to Transaction Menue...";
	system("pause>0");
	ShowATMMainMenue(AccountNumber);
}

enum enATMMainMenueOptions
{
	eQuickWithdraw = 1, eNormalWithdraw = 2,
	eDeposit = 3, eCheckBalance = 4,
	eLogout = 5
};

short ReadChoice()
{
	short Choice;
	cout << "\nChoose what do you want to do? [1 to 5]? ";
	cin >> Choice;
	return Choice;
}

void Deposit(string AccountNumber, vector<stClient>& Clients)
{
	stClient Client;
	char Answer = 'n';
	if (FindClient(ClientsFileName, AccountNumber, Client))
	{
		double amount;
		cout << "\nPlease enter deposit amount? ";
		cin >> amount;
		cout << "Are you sure you want perform tihs transaction? y/n ? ";
		cin >> Answer;
		if (toupper(Answer) == 'Y')
		{
			for (auto& Client : Clients)
			{
				if (Client.AccountNumber == AccountNumber)
				{
					Client.AccountBalance += amount;
					AddClientsAfterUpdate(ClientsFileName, Clients);
					cout << "\nDeposit Successfully, New balance is " << Client.AccountBalance << ".\n";
					break;
				}
			}
		}
	}
}

void ShowDepositScreen(string AccountNumber)
{
	cout << "-------------------------------------------------------------\n";
	cout << "\t\tDeposit Screen\n";
	cout << "-------------------------------------------------------------\n";
	vector<stClient> Clients = ReadClientsFromFile(ClientsFileName);
	Deposit(AccountNumber, Clients);
}

enum enQuickWithdraw {
	etwenty = 1, fifty = 2, eonehundred = 3,
	etwohundred = 4, efourhundred = 5, esixhundred = 6,
	eeighthundred = 7, eonethousand = 8, eExit = 9
};

short ReadQuickWithdrawChoice()
{
	short Choice;
	cout << "\nChoose what do you want to do? [1 to 8]? ";
	cin >> Choice;
	return Choice;
}

void QuickWithdraw(string AccountNumber, vector<stClient>& Clients)
{
	stClient Client;
	char Answer = 'n';
	if (FindClient(ClientsFileName, AccountNumber, Client))
	{
		cout << "Your Balance is " << Client.AccountBalance << endl;
		double amount;
		switch ((enQuickWithdraw)ReadQuickWithdrawChoice())
		{
		case enQuickWithdraw::etwenty:
		{
			amount = 20;
			break;
		}
		case enQuickWithdraw::fifty:
		{
			amount = 50;
			break;
		}
		case enQuickWithdraw::eonehundred:
		{
			amount = 100;
			break;
		}
		case enQuickWithdraw::etwohundred:
		{
			amount = 200;
			break;
		}
		case enQuickWithdraw::efourhundred:
		{
			amount = 400;
			break;
		}
		case enQuickWithdraw::esixhundred:
		{
			amount = 600;
			break;
		}
		case enQuickWithdraw::eeighthundred:
		{
			amount = 800;
			break;
		}
		case enQuickWithdraw::eonethousand:
		{
			amount = 1000;
			break;
		}
		case enQuickWithdraw::eExit:
		{
			return;
		}
		}
		for (auto& Client : Clients)
		{
			if (Client.AccountNumber == AccountNumber)
			{
				if (Client.AccountBalance < amount)
				{
					cout << "\nAmount exceeds the balance, you can withdraw up to : " << Client.AccountBalance;
					return;
				}
				cout << "Are you sure you want perform tihs transaction? y/n ? ";
				cin >> Answer;
				if (toupper(Answer) == 'Y')
				{
					Client.AccountBalance -= amount;
					AddClientsAfterUpdate(ClientsFileName, Clients);
					cout << "\nWithdraw Successfully, New balance is " << Client.AccountBalance << ".\n";
				}
				break;
			}
		}
	}
}

void ShowQuicklWithdrawScreen(string AccountNumber)
{
	cout << "-------------------------------------------------------------\n";
	cout << "\t\tQuick Withdraw Screen\n";
	cout << "-------------------------------------------------------------\n";
	cout << "-------------------------------------------------------------\n";
	cout << "[1] 20" << setw(20) << left << "[2] 50" << setw(20) << endl;
	cout << "[3] 100" << setw(20) << left << "[4] 200" << setw(20) << endl;
	cout << "[5] 400" << setw(20) << left << "[6] 600" << setw(20) << endl;
	cout << "[7] 800" << setw(20) << left << "[8] 1000" << setw(20) << endl;
	cout << "[9] Exit" << setw(20) << endl;
	cout << "-------------------------------------------------------------\n";
	vector<stClient> Clients = ReadClientsFromFile(ClientsFileName);
	QuickWithdraw(AccountNumber, Clients);
}

void Withdraw(string AccountNumber, vector<stClient>& Clients)
{
	stClient Client;
	char Answer = 'n';
	if (FindClient(ClientsFileName, AccountNumber, Client))
	{
		int amount;
		cout << "\nPlease enter Withdraw amount multiple of 5's ? ";
		cin >> amount;
		for (auto& TClient : Clients)
		{
			if (TClient.AccountNumber == AccountNumber)
			{
				if (amount > TClient.AccountBalance)
				{
					cout << "\nAmount exceeds the balance, you can withdraw up to : " << TClient.AccountBalance;
					return;
				}
				while (amount % 5 != 0)
				{
					
					cout << "Please enter Withdraw amount multiple of 5's ? ";
					cin >> amount;
				}
				cout << "Are you sure you want perform tihs transaction? y/n ? ";
				cin >> Answer;
				if (toupper(Answer) == 'Y')
				{
					TClient.AccountBalance -= amount;
					AddClientsAfterUpdate(ClientsFileName, Clients);
					cout << "\nWithdraw Successfully, New balance is " << TClient.AccountBalance << ".\n";
				}
				break;
			}
		}
	}
}

void ShowNormalWithdrawScreen(string AccountNumber)
{
	cout << "-------------------------------------------------------------\n";
	cout << "\t\tNormal Withdraw Screen\n";
	cout << "-------------------------------------------------------------\n";
	vector<stClient> Clients = ReadClientsFromFile(ClientsFileName);
	Withdraw(AccountNumber, Clients);
}

void CheckBalance(string AccountNumber)
{
	vector<stClient> Clients = ReadClientsFromFile(ClientsFileName);
	stClient Client;
	if (FindClient(ClientsFileName, AccountNumber, Client))
	{
		cout << "\nYour balance is " << Client.AccountBalance << ".\n";
	}
}

void PerformATMMainMenueOption(enATMMainMenueOptions ATMMainMenueOption, string AccountNumber)
{
	switch (ATMMainMenueOption)
	{
	case enATMMainMenueOptions::eQuickWithdraw:
	{
		system("cls");
		ShowQuicklWithdrawScreen(AccountNumber);
		GoBackToATMMainMenue(AccountNumber);
		break;
	}
	case enATMMainMenueOptions::eNormalWithdraw:
	{
		system("cls");
		ShowNormalWithdrawScreen(AccountNumber);
		GoBackToATMMainMenue(AccountNumber);
		break;
	}
	case enATMMainMenueOptions::eDeposit:
	{
		system("cls");
		ShowDepositScreen(AccountNumber);
		GoBackToATMMainMenue(AccountNumber);
		break;
	}
	case enATMMainMenueOptions::eCheckBalance:
	{
		system("cls");
		CheckBalance(AccountNumber);
		GoBackToATMMainMenue(AccountNumber);
	}
	case enATMMainMenueOptions::eLogout:
	{
		system("cls");
		Login();
	}
	}
}

void ShowATMMainMenue(string AccountNumber)
{
	system("cls");
	cout << "=============================================================\n";
	cout << "\t\tATM Main Menue Screen\n";
	cout << "=============================================================\n";
	cout << "\t[1] Quick Withdraw.\n";
	cout << "\t[2] Normal Withdraw.\n";
	cout << "\t[3] Deposit.\n";
	cout << "\t[4] Check Balance.\n";
	cout << "\t[5] Logout.\n";
	cout << "=============================================================\n";
	PerformATMMainMenueOption((enATMMainMenueOptions)ReadChoice(), AccountNumber);
}

bool CheckAccountNumberPincode(string FileName, stClient Info, string delim = "#//#")
{
	vector <stClient> Infos = ReadClientsFromFile(FileName, delim);
	for (auto& Infot : Infos)
	{
		if (Infot.AccountNumber == Info.AccountNumber && Infot.PinCode == Info.PinCode)
		{
			return true;
		}
	}
	return false;
}

void Login()
{
	cout << "================================\n";
	cout << "\tLogin Screen\n";
	cout << "================================\n";
	stClient LoginInfo = ReadClientInfo();
	while (!CheckAccountNumberPincode(ClientsFileName, LoginInfo))
	{
		cout << "Invalid Account Number/PinCode!\n";
		LoginInfo = ReadClientInfo();

	}
	ShowATMMainMenue(LoginInfo.AccountNumber);
	
}

int main()
{
	Login();
	return 0;
}