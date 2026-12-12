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
	bool MarkForDelete = false;
};

void ShowMainMenue();

void ShowTransactionMenue();

bool FindClient(string FileName, string AccountNumber, stClient& EmptyClient, string delim = "#//#");

stClient ReadClientInfo(string AccountNumber)
{
	stClient Client;
	Client.AccountNumber = AccountNumber;
	cout << "\nEnter PinCode? ";
	cin >> Client.PinCode;
	cout << "\nEnter Name? ";
	getline(cin >> ws, Client.Name);
	cout << "\nEnter Phone? ";
	cin >> Client.Phone;
	cout << "\nEnter AccountBalance? ";
	cin >> Client.AccountBalance;
	return Client;
}

string ReadAccountNumber()
{
	string AccountNumber;
	stClient Client;
	cout << "\nEnter Account Number? ";
	getline(cin >> ws, AccountNumber);
	while (FindClient(ClientsFileName, AccountNumber, Client))
	{
		cout << "\nClient with [" << AccountNumber << "] already exists, Enter another Account Number? ";
		getline(cin >> ws, AccountNumber);
	}
	return AccountNumber;
}

string ReadAccountNumberMustBeExist()
{
	string AccountNumber;
	stClient Client;
	cout << "\nEnter Account Number? ";
	getline(cin >> ws, AccountNumber);
	while (FindClient(ClientsFileName, AccountNumber, Client)==0)
	{
		cout << "\nClient with [" << AccountNumber << "] does not exist.\nPlease enter another Account Number? ";
		getline(cin >> ws, AccountNumber);
	}
	return AccountNumber;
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

void PrintClientCard(stClient Client)
{
	cout << "-------------------------------------------------------------\n";
	cout << "Account Number: " << Client.AccountNumber << endl;
	cout << "Pin Code: " << Client.PinCode << endl;
	cout << "Name: " << Client.Name << endl;
	cout << "Phone: " << Client.Phone << endl;
	cout << "Account Balance: " << Client.AccountBalance << endl;
	cout << "-------------------------------------------------------------\n";
}

void PrintClientRecord(stClient Client)
{
	cout << "|" << left << setw(15) << Client.AccountNumber;
	cout << "|" << left << setw(10) << Client.PinCode;
	cout << "|" << left << setw(40) << Client.Name;
	cout << "|" << left << setw(12) << Client.Phone;
	cout << "|" << left << setw(12) << Client.AccountBalance;
}

void ShowClients(string FileName, string delim = "#//#") 
{
	vector<stClient> Clients = ReadClientsFromFile(FileName, delim);
	cout << "\n\t\t\t\t\tClient List (" << Clients.size() << ") Client(s).\n";
	cout << "_________________________________________________________________";
	cout << "_____________________________________\n\n";
	cout << "|" << left << setw(15) << "AccountNumber";
	cout << "|" << left << setw(10) << "PinCode";
	cout << "|" << left << setw(40) << "Name";
	cout << "|" << left << setw(12) << "Phone";
	cout << "|" << left << setw(12) << "AccountBalance";
	cout << "\n_________________________________________________________________";
	cout << "_____________________________________\n\n";
	for (auto Client : Clients)
	{
		PrintClientRecord(Client);
		cout << endl;
	}
	cout << "\n_________________________________________________________________";
	cout << "_____________________________________\n\n";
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
		if (MyFile.is_open()&&Client.MarkForDelete == false)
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

void AddNewClient()
{
	stClient Client;
	Client = ReadClientInfo(ReadAccountNumber());
	AddDataLineToFile(ClientsFileName, ClientStructToLine(Client));
}

void AddNewClients()
{
	char AddMore = 'Y';
	do
	{
		cout << "Adding New Client:\n\n";
		AddNewClient();
		cout << "\nClient Added Successfully, do you want to add more clients? Y/N? ";
		cin >> AddMore;
	} while (toupper(AddMore) == 'Y');
}

void ShowAddClientsScreen()
{
	cout << "-------------------------------------------------------------\n";
	cout << "\t\tAdd New Clients Screen\n";
	cout << "-------------------------------------------------------------\n";
	AddNewClients();
}

bool MarkClientForDeleteByAccountNumber(string AccountNumber, vector <stClient>& vClients)
{
	for (stClient& C : vClients)
	{
		if (C.AccountNumber == AccountNumber)
		{
			C.MarkForDelete = true;
			return true;
		}
	}
	return false;
}

void DeleteClient(string AccountNumber, vector<stClient>& Clients)
{
	stClient Client;
	char Answer = 'n';
	if (FindClient(ClientsFileName, AccountNumber, Client))
	{
		PrintClientCard(Client);
		cout << "Are you sure you want delete this client? y/n ? ";
		cin >> Answer;
		if (toupper(Answer) == 'Y')
		{
			MarkClientForDeleteByAccountNumber(AccountNumber, Clients);
			AddClientsAfterUpdate(ClientsFileName, Clients);
			Clients = ReadClientsFromFile(ClientsFileName);
			cout << "\nClient Deleted Successfully.\n"; 
		}
	}
}

void ShowDeleteClientScreen()
{
	cout << "-------------------------------------------------------------\n";
	cout << "\t\tDelete Client Screen\n";
	cout << "-------------------------------------------------------------\n";
	vector<stClient> Clients = ReadClientsFromFile(ClientsFileName);
	string AccountNumber = ReadAccountNumberMustBeExist();
	DeleteClient(AccountNumber, Clients);
}

void UpdateClient(string AccountNumber, vector<stClient>& Clients)
{
	stClient Client;
	char Answer = 'n';
	if (FindClient(ClientsFileName, AccountNumber, Client))
	{
		PrintClientCard(Client);
		cout << "Are you sure you want Update this client? y/n ? ";
		cin >> Answer;
		if (toupper(Answer) == 'Y')
		{
			for (auto& Client : Clients)
			{
				if (Client.AccountNumber == AccountNumber)
				{
					Client = ReadClientInfo(AccountNumber);
					break;
				}
			}
			AddClientsAfterUpdate(ClientsFileName, Clients);
			cout << "\nClient Updated Successfully.\n";
		}
	}
}

void ShowUpdateClientScreen()
{
	cout << "-------------------------------------------------------------\n";
	cout << "\t\tUpdate Client Screen\n";
	cout << "-------------------------------------------------------------\n";
	vector<stClient> Clients = ReadClientsFromFile(ClientsFileName);
	string AccountNumber = ReadAccountNumberMustBeExist();
	UpdateClient(AccountNumber, Clients);
}

void ShowFindClientScreen()
{
	cout << "-------------------------------------------------------------\n";
	cout << "\t\tFind Client Screen\n";
	cout << "-------------------------------------------------------------\n";
	vector<stClient> Clients = ReadClientsFromFile(ClientsFileName);
	stClient Client;
	string AccountNumber;
	cout << "\nEnter Account Number? ";
	getline(cin >> ws, AccountNumber);
	if (FindClient(ClientsFileName, AccountNumber, Client))
	{
		PrintClientCard(Client);
	}
	else
	{
		cout << "\nClient with [" << AccountNumber << "] is Not Found.\n";
	}
}

void ShowEndScreen()
{
	cout << "-------------------------------------------------------------\n";
	cout << "\t\tProgram Ends :-)\n";
	cout << "-------------------------------------------------------------\n";
}

bool FindClient(string FileName, string AccountNumber, stClient& EmptyClient, string delim )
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

void GoBackToMainMenue()
{
	cout << "\n\nPress any key to go back to Main Menue...";
	system("pause>0");
	ShowMainMenue();
}

void GoBackToTransactionMenue()
{
	cout << "\n\nPress any key to go back to Transaction Menue...";
	system("pause>0");
	ShowTransactionMenue();
}

enum enMainMenueOptions
{
	eListClients = 1, eAddNewClient = 2,
	enDeleteClient = 3, eUpdateClient = 4,
	eFindClient = 5, eTransaction = 6, eExit = 7
};

enum enTransactionMenueOptions
{
	eDeposit = 1, eWithdraw = 2,
	eTotalBalances = 3, eMainMenue = 4
};

short ReadChoice()
{
	short Choice;
	cout << "\nChoose what do you want to do? [1 to 7]? ";
	cin >> Choice;
	return Choice;
}

short ReadTransactionChoice()
{
	short Choice;
	cout << "\nChoose what do you want to do? [1 to 4]? ";
	cin >> Choice;
	return Choice;
}

void PerformMAinMenueOption(enMainMenueOptions MainMenueOption)
{
	switch (MainMenueOption)
	{
		case enMainMenueOptions::eListClients:
		{
			system("cls");
			ShowClients(ClientsFileName);
			GoBackToMainMenue();
			break;
		}
		case enMainMenueOptions::eAddNewClient:
		{
			system("cls");
			ShowAddClientsScreen();
			GoBackToMainMenue();
			break;
		}
		case enMainMenueOptions::enDeleteClient:
		{
			system("cls");
			ShowDeleteClientScreen();
			GoBackToMainMenue();
			break;
		}
		case enMainMenueOptions::eUpdateClient:
		{
			system("cls");
			ShowUpdateClientScreen();
			GoBackToMainMenue();
			break;
		}
		case enMainMenueOptions::eFindClient:
		{
			system("cls");
			ShowFindClientScreen();
			GoBackToMainMenue();
			break;
		}
		case enMainMenueOptions::eTransaction:
		{
			system("cls");
			ShowTransactionMenue();
			break;
		}
		case enMainMenueOptions::eExit:
		{
			system("cls");
			ShowEndScreen();
			break;
		}
	}
}

void ShowMainMenue()
{
	system("cls");
	cout << "=============================================================\n";
	cout << "\t\tMain Menue Screen\n";
	cout << "=============================================================\n";
	cout << "\t[1] Show Client List.\n";
	cout << "\t[2] Add New Client.\n";
	cout << "\t[3] Delete Client.\n";
	cout << "\t[4] Update Client Info.\n";
	cout << "\t[5] Find Client.\n";
	cout << "\t[6] Transaction.\n";
	cout << "\t[7] Exit.\n";
	cout << "=============================================================\n";
	PerformMAinMenueOption((enMainMenueOptions)ReadChoice());
}

void Deposit(string AccountNumber, vector<stClient>& Clients)
{
	stClient Client;
	char Answer = 'n';
	if (FindClient(ClientsFileName, AccountNumber, Client))
	{
		PrintClientCard(Client);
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
					cout << "\nDeposit Successfully, New balance is " << Client.AccountBalance<<".\n";
					break;
				}
			}
		}
	}
}

void ShowDepositScreen()
{
	cout << "-------------------------------------------------------------\n";
	cout << "\t\tDeposit Screen\n";
	cout << "-------------------------------------------------------------\n";
	vector<stClient> Clients = ReadClientsFromFile(ClientsFileName); 
	string AccountNumber = ReadAccountNumberMustBeExist();
	Deposit(AccountNumber, Clients);
}

void Withdraw(string AccountNumber, vector<stClient>& Clients)
{
	stClient Client;
	char Answer = 'n';
	if (FindClient(ClientsFileName, AccountNumber, Client))
	{
		PrintClientCard(Client);
		double amount;
		cout << "\nPlease enter Withdraw amount? ";
		cin >> amount;
		for (auto& Client : Clients)
		{
			if (Client.AccountNumber == AccountNumber)
			{
				while (Client.AccountBalance < amount)
				{
					cout << "\nAmount exceeds the balance, you can withdraw up to : " << Client.AccountBalance;
					cout << "\nPlease anthor Withdraw amount? ";
					cin >> amount;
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

void ShowWithdrawScreen()
{
	cout << "-------------------------------------------------------------\n";
	cout << "\t\tDeposit Withdraw Screen\n";
	cout << "-------------------------------------------------------------\n";
	vector<stClient> Clients = ReadClientsFromFile(ClientsFileName);
	string AccountNumber = ReadAccountNumberMustBeExist();
	Withdraw(AccountNumber, Clients);
}

void ShowTotalBalances(string FileName, string delim = "#//#")
{
	vector<stClient> Clients = ReadClientsFromFile(FileName, delim);
	double TotalBalances = 0;
	cout << "\n\t\t\t\t\tBalances List (" << Clients.size() << ") Client(s).\n";
	cout << "_________________________________________________________________";
	cout << "_____________________________________\n\n";
	cout << "|" << left << setw(15) << "AccountNumber";
	cout << "|" << left << setw(40) << "Client Name";
	cout << "|" << left << setw(12) << "AccountBalance";
	cout << "\n_________________________________________________________________";
	cout << "_____________________________________\n\n";
	for (auto Client : Clients)
	{
		TotalBalances += Client.AccountBalance;
		cout << "|" << left << setw(15) << Client.AccountNumber;
		cout << "|" << left << setw(40) << Client.Name;
		cout << "|" << left << setw(12) << Client.AccountBalance<< endl;
	}
	cout << "\n_________________________________________________________________";
	cout << "_____________________________________\n\n";
	cout << "\t\t\t\t\tTotal Balances = " << TotalBalances << "\n";

}

void PerformTransactionMenueOption(enTransactionMenueOptions TransactionMenueOption)
{
	switch (TransactionMenueOption)
	{
		case enTransactionMenueOptions::eDeposit:
		{
			system("cls");
			ShowDepositScreen();
			GoBackToTransactionMenue();
			break;
		}
		case enTransactionMenueOptions::eWithdraw:
		{
			system("cls");
			ShowWithdrawScreen();
			GoBackToTransactionMenue();
			break;
		}
		case enTransactionMenueOptions::eTotalBalances:
		{
			system("cls");
			ShowTotalBalances(ClientsFileName);
			GoBackToTransactionMenue();
			break;
		}
		case enTransactionMenueOptions::eMainMenue:
		{
			ShowMainMenue();
		}
	}
}

void ShowTransactionMenue()
{
	system("cls");
	cout << "=============================================================\n";
	cout << "\t\tTransaction Menue Screen\n";
	cout << "=============================================================\n";
	cout << "\t[1] Deposit.\n";
	cout << "\t[2] Withdraw.\n";
	cout << "\t[3] Total Balances.\n";
	cout << "\t[4] Main Menue.\n";
	cout << "=============================================================\n";
	PerformTransactionMenueOption((enTransactionMenueOptions)ReadTransactionChoice());
}
int main()
{
	ShowMainMenue();
	return 0;
}
