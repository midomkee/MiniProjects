#include <iostream>
#include <iomanip>
#include <fstream>
#include <string>
#include <vector>
#include "Inputs.h"
using namespace std;

const string ClientsFileName = "Clients.txt";
const string UsersFileName = "Users.txt";

struct stClient
{
	string AccountNumber;
	string PinCode;
	string Name;
	string Phone;
	double AccountBalance;
	bool MarkForDelete = false;
};
struct stLoginInfo 
{
	string Username;
	string Password;
	short Permissions;
	bool MarkForDelete = false;
};

void ShowMainMenue(string Username);

void ShowTransactionMenue(string Username);

void ShowManageUsersMenue(string Username);

vector<stLoginInfo> ReadLoginInfoFromFile(string FileName, string delim = "#//#");

bool FindClient(string FileName, string AccountNumber, stClient& EmptyClient, string delim = "#//#");

void Login();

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
	while (FindClient(ClientsFileName, AccountNumber, Client) == 0)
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
		if (MyFile.is_open() && Client.MarkForDelete == false)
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

void GoBackToMainMenue(string Username)
{
	cout << "\n\nPress any key to go back to Main Menue...";
	system("pause>0");
	ShowMainMenue(Username);
}

void GoBackToTransactionMenue(string Username)
{
	cout << "\n\nPress any key to go back to Transaction Menue...";
	system("pause>0");
	ShowTransactionMenue(Username);
}

enum enMainMenueOptions
{
	eListClients = 1, eAddNewClient = 2,
	enDeleteClient = 3, eUpdateClient = 4,
	eFindClient = 5, eTransaction = 6, eManageUsers = 7, eLogout = 8
};

enum enTransactionMenueOptions
{
	eDeposit = 1, eWithdraw = 2,
	eTotalBalances = 3, eMainMenue = 4
};

short ReadChoice()
{
	short Choice;
	cout << "\nChoose what do you want to do? [1 to 8]? ";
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

bool CheckPermissions(string FileName, string Username, short FunPermission, string delim = "#//#")
{
	vector <stLoginInfo> Infos = ReadLoginInfoFromFile(FileName, delim);
	for (auto& Infot : Infos)
	{
		if (Infot.Username == Username )
		{
			return (FunPermission & Infot.Permissions) || Infot.Permissions == -1;
		}
	}
	return false;
}

void PerformMAinMenueOption(enMainMenueOptions MainMenueOption, string Username)
{
	switch (MainMenueOption)
	{
	case enMainMenueOptions::eListClients:
	{
		system("cls");
		if (CheckPermissions(UsersFileName, Username, 1))
		{
			ShowClients(ClientsFileName);
		}
		else
		{
			cout << "\n---------------------------------\n";
			cout << "Access Denied,\n";
			cout << "You dont Have Permission To Do this,\n";
			cout << "Please Conact Your Admin.\n";
			cout << "\n---------------------------------\n";
		}
		GoBackToMainMenue(Username);
		break;
	}
	case enMainMenueOptions::eAddNewClient:
	{
		system("cls");
		if (CheckPermissions(UsersFileName, Username, 2))
		{
			ShowAddClientsScreen();
		}
		else
		{
			cout << "\n---------------------------------\n";
			cout << "Access Denied,\n";
			cout << "You dont Have Permission To Do this,\n";
			cout << "Please Conact Your Admin.\n";
			cout << "\n---------------------------------\n";
		}
		GoBackToMainMenue(Username);
		break;
	}
	case enMainMenueOptions::enDeleteClient:
	{
		system("cls");
		if (CheckPermissions(UsersFileName, Username, 4))
		{
			ShowDeleteClientScreen();
		}
		else
		{
			cout << "\n---------------------------------\n";
			cout << "Access Denied,\n";
			cout << "You dont Have Permission To Do this,\n";
			cout << "Please Conact Your Admin.\n";
			cout << "\n---------------------------------\n";
		}
		GoBackToMainMenue(Username);
		break;
	}
	case enMainMenueOptions::eUpdateClient:
	{
		system("cls");
		if (CheckPermissions(UsersFileName, Username, 8))
		{
			ShowUpdateClientScreen();
		}
		else
		{
			cout << "\n---------------------------------\n";
			cout << "Access Denied,\n";
			cout << "You dont Have Permission To Do this,\n";
			cout << "Please Conact Your Admin.\n";
			cout << "\n---------------------------------\n";
		}
		GoBackToMainMenue(Username);
		break;
	}
	case enMainMenueOptions::eFindClient:
	{
		system("cls");
		if (CheckPermissions(UsersFileName, Username, 16))
		{
			ShowFindClientScreen();
		}
		else
		{
			cout << "\n---------------------------------\n";
			cout << "Access Denied,\n";
			cout << "You dont Have Permission To Do this,\n";
			cout << "Please Conact Your Admin.\n";
			cout << "\n---------------------------------\n";
		}
		GoBackToMainMenue(Username);
		break;
	}
	case enMainMenueOptions::eTransaction:
	{
		system("cls");
		if (CheckPermissions(UsersFileName, Username, 32))
		{
			ShowTransactionMenue(Username);
		}
		else
		{
			cout << "\n---------------------------------\n";
			cout << "Access Denied,\n";
			cout << "You dont Have Permission To Do this,\n";
			cout << "Please Conact Your Admin.\n";
			cout << "\n---------------------------------\n";
			GoBackToMainMenue(Username);
		}
		break;
	}
	case enMainMenueOptions::eManageUsers:
	{
		system("cls");
		if (CheckPermissions(UsersFileName, Username, 64))
		{
			ShowManageUsersMenue(Username);
		}
		else
		{
			cout << "\n---------------------------------\n";
			cout << "Access Denied,\n";
			cout << "You dont Have Permission To Do this,\n";
			cout << "Please Conact Your Admin.\n";
			cout << "\n---------------------------------\n";
			GoBackToMainMenue(Username);
		}
		break;
	}
	case enMainMenueOptions::eLogout:
	{
		system("cls");
		Login();
		break;
	}
	}
}

void ShowMainMenue(string Username)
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
	cout << "\t[7] Manage Users.\n";
	cout << "\t[8] Logout.\n";
	cout << "=============================================================\n";
	PerformMAinMenueOption((enMainMenueOptions)ReadChoice(),Username);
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
					cout << "\nDeposit Successfully, New balance is " << Client.AccountBalance << ".\n";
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
		cout << "|" << left << setw(12) << Client.AccountBalance << endl;
	}
	cout << "\n_________________________________________________________________";
	cout << "_____________________________________\n\n";
	cout << "\t\t\t\t\tTotal Balances = " << TotalBalances << "\n";

}

void PerformTransactionMenueOption(enTransactionMenueOptions TransactionMenueOption, string Username)
{
	switch (TransactionMenueOption)
	{
	case enTransactionMenueOptions::eDeposit:
	{
		system("cls");
		ShowDepositScreen();
		GoBackToTransactionMenue(Username);
		break;
	}
	case enTransactionMenueOptions::eWithdraw:
	{
		system("cls");
		ShowWithdrawScreen();
		GoBackToTransactionMenue(Username);
		break;
	}
	case enTransactionMenueOptions::eTotalBalances:
	{
		system("cls");
		ShowTotalBalances(ClientsFileName);
		GoBackToTransactionMenue(Username);
		break;
	}
	case enTransactionMenueOptions::eMainMenue:
	{
		ShowMainMenue(Username);
	}
	}
}

void ShowTransactionMenue(string Username)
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
	PerformTransactionMenueOption((enTransactionMenueOptions)ReadTransactionChoice(), Username);
}

stLoginInfo ReadLoginInfo()
{
	stLoginInfo Info;
	cout << "Enter Username? ";
	cin >> Info.Username;
	cout << "Enter Password? ";
	cin >> Info.Password;
	return Info;
}

stLoginInfo ConvertLineToLoginInfo(string Line, string delim = "#//#")
{
	stLoginInfo Info;
	vector<string> vSepratedLine = SplitString(Line, delim);
	Info.Username = vSepratedLine[0];
	Info.Password = vSepratedLine[1];
	Info.Permissions = stoi(vSepratedLine[2]);
	return Info;
}

string UserStructToLine(stLoginInfo User, string delim = "#//#")
{
	string Line = "";
	Line += User.Username + delim;
	Line += User.Password + delim;
	Line += to_string(User.Permissions);
	return Line;
}

vector<stLoginInfo> ReadLoginInfoFromFile(string FileName, string delim)
{
	fstream MyFile;
	vector <stLoginInfo> Infos;

	MyFile.open(FileName, ios::in);
	if (MyFile.is_open())
	{
		string Line;
		stLoginInfo Info;
		while (getline(MyFile, Line))
		{
			if (Line != "")
			{
				Info = ConvertLineToLoginInfo(Line, delim);
				Infos.push_back(Info);
			}
		}
		MyFile.close();
	}
	return Infos;
}

enum enManageUsersMenueOptions
{
	eListUsers = 1, eAddNewUser = 2,
	eDeleteUser = 3, eUpdateUser = 4, 
	FindUser = 5, MainMenue = 6
};

short ReadManageUsersMenueChoice()
{
	short Choice;
	cout << "\nChoose what do you want to do? [1 to 6]? ";
	cin >> Choice;
	return Choice;
}

void GoBackToManageUsersMenue(string Username)
{
	cout << "\n\nPress any key to go back to ManageUsersMenue...";
	system("pause>0");
	ShowManageUsersMenue(Username);
}

void ShowUsersList(string FileName, string delim = "#//#")
{
	vector<stLoginInfo> Infos = ReadLoginInfoFromFile(FileName, delim);
	cout << "\n\t\t\t\t\tUsers List (" << Infos.size() << ") User(s).\n";
	cout << "_________________________________________________________________";
	cout << "_____________________________________\n\n";
	cout << "| " << left << setw(15) << "User Name";
	cout << "| " << left << setw(40) << "Password";
	cout << "| " << left << setw(12) << "Permissions";
	cout << "\n_________________________________________________________________";
	cout << "_____________________________________\n\n";
	for (auto Info : Infos)
	{
		cout << "| " << left << setw(15) << Info.Username;
		cout << "| " << left << setw(40) << Info.Password;
		cout << "| " << left << setw(12) << Info.Permissions << endl;
	}
	cout << "\n_________________________________________________________________";
	cout << "_____________________________________\n\n";
}

bool UsernameIsFound(string Username, string FileName, stLoginInfo& Info, string delim = "#//#")
{
	vector <stLoginInfo> Infos = ReadLoginInfoFromFile(FileName, delim);
	for (auto& Infot : Infos)
	{
		if (Infot.Username == Username)
		{
			Info = Infot;
			return true;
		}
	}
	return false;
}

short ReadPermissions()
{
	short Permission = -1;
	char YOrN = 'Y';
	cout << "Do you want to give full access? Y/N? ";
	cin >> YOrN;
	if (toupper(YOrN)=='Y')
	{
		return Permission;
	}
	else
	{
		Permission = 0;
		cout << "Do you want to give access to :\n";
		cout << "\nShow Client List? Y/N? ";
		cin >> YOrN;
		if (toupper(YOrN) == 'Y')
		{
			Permission += 1;
		}
		cout << "\nAdd New Client? Y/N? ";
		cin >> YOrN;
		if (toupper(YOrN) == 'Y')
		{
			Permission += 2;
		}
		cout << "\nDelete Client? Y/N? ";
		cin >> YOrN;
		if (toupper(YOrN) == 'Y')
		{
			Permission += 4;
		}
		cout << "\nUpdate Client? Y/N? ";
		cin >> YOrN;
		if (toupper(YOrN) == 'Y')
		{
			Permission += 8;
		}
		cout << "\nFind Client? Y/N? ";
		cin >> YOrN;
		if (toupper(YOrN) == 'Y')
		{
			Permission += 16;
		}
		cout << "\nTransaction? Y/N? ";
		cin >> YOrN;
		if (toupper(YOrN) == 'Y')
		{
			Permission += 32;
		}
		cout << "\nManage Users? Y/N? ";
		cin >> YOrN;
		if (toupper(YOrN) == 'Y')
		{
			Permission += 64;
		}
		return Permission;
	}
}

void AddNewUser()
{
	stLoginInfo Info;
	Info = ReadLoginInfo();
	while (UsernameIsFound(Info.Username, UsersFileName, Info))
	{
		cout << "User with [" << Info.Username << "] already exists, Enter another Username? ";
		cin >> Info.Username;
		cout << "Enter Password? ";
		cin >> Info.Password;
	}
	Info.Permissions = ReadPermissions();
	AddDataLineToFile(UsersFileName, UserStructToLine(Info));
}

void AddNewUsers()
{
	char AddMore = 'Y';
	do
	{
		cout << "Adding New User:\n\n";
		AddNewUser();
		cout << "\nUser Added Successfully, do you want to add more Users? Y/N? ";
		cin >> AddMore;
	} while (toupper(AddMore) == 'Y');
}

void ShowAddUsersScreen()
{
	cout << "-------------------------------------------------------------\n";
	cout << "\t\tAdd New User Screen\n";
	cout << "-------------------------------------------------------------\n";
	AddNewUsers();
}

void PrintUserCard(stLoginInfo User)
{
	cout << "-------------------------------------------------------------\n";
	cout << "Username: " << setw(13) << left << User.Username << endl;
	cout << "Password: " << setw(13) << left << User.Password << endl;
	cout << "Permissions: "<<setw(13)<<left << User.Permissions << endl;
	cout << "-------------------------------------------------------------\n";
}

bool MarkUserForDeleteByUsername(string Username, vector <stLoginInfo>& vUsers)
{
	for (stLoginInfo& U : vUsers)
	{
		if (U.Username == Username)
		{
			U.MarkForDelete = true;
			return true;
		}
	}
	return false;
}

void AddUsersAfterUpdate(string FileName, vector <stLoginInfo> Users, string delim = "#//#")
{
	fstream MyFile;
	MyFile.open(FileName, ios::out);
	MyFile.close();
	MyFile.open(FileName, ios::out | ios::app);
	for (auto& User : Users)
	{
		string UserLine = UserStructToLine(User);
		if (MyFile.is_open() && User.MarkForDelete == false)
		{
			MyFile << UserLine << endl;
		}
	}
	MyFile.close();
}

void DeleteUser(string Username, vector<stLoginInfo>& Users)
{
	MarkUserForDeleteByUsername(Username, Users);
	AddUsersAfterUpdate(UsersFileName, Users);
	cout << "\nUser Deleted Successfully.\n";
}

void ShowDeleteUserScreen()
{
	cout << "-------------------------------------------------------------\n";
	cout << "\t\tDelete Users Screen\n";
	cout << "-------------------------------------------------------------\n";
	vector<stLoginInfo> Users = ReadLoginInfoFromFile(UsersFileName);
	string Username;
	cout << "Enter Username? ";
	cin >> Username;
	if (Username=="Admin")
	{
		cout << "\nYou cannot Delete This User.\n";
		return;
	}
	stLoginInfo User;
	while (!UsernameIsFound(Username, UsersFileName, User))
	{
		cout << "User with [" << Username << "] Is Not Found, Enter another Username? ";
		cin >> Username;
	}
	PrintUserCard(User);
	char Answer = 'n';
	cout << "Are you sure you want delete this User? y/n ? ";
	cin >> Answer;
	if (toupper(Answer) == 'Y')
	{
		DeleteUser(Username, Users);
	}
}

void UpdateUser(string Username, vector<stLoginInfo>& Users)
{
	for (auto& User : Users)
	{
		if (User.Username == Username)
		{
			cout << "Enter Password? ";
			cin >> User.Password;
			User.Permissions = ReadPermissions();
			break;
		}
	}
	AddUsersAfterUpdate(UsersFileName, Users);
	cout << "\nUser Updated Successfully.\n";
}

void ShowUpdateUserScreen()
{
	cout << "-------------------------------------------------------------\n";
	cout << "\t\tUpdate User Screen\n";
	cout << "-------------------------------------------------------------\n";
	vector<stLoginInfo> Users = ReadLoginInfoFromFile(UsersFileName);
	string Username;
	cout << "Enter Username? ";
	cin >> Username;
	stLoginInfo User;
	while (!UsernameIsFound(Username, UsersFileName, User))
	{
		cout << "User with [" << Username << "] Is Not Found, Enter another Username? ";
		cin >> Username;
	}
	PrintUserCard(User);
	char Answer = 'n';
	cout << "Are you sure you want Update this User? y/n ? ";
	cin >> Answer;
	if (toupper(Answer) == 'Y')
	{
		UpdateUser(Username, Users);
	}
}

void ShowFindUserScreen()
{
	cout << "-------------------------------------------------------------\n";
	cout << "\t\tFind User Screen\n";
	cout << "-------------------------------------------------------------\n";
	stLoginInfo User;
	string Username;
	cout << "\nEnter Username? ";
	cin >> Username;
	if (UsernameIsFound(Username, UsersFileName, User))
	{
		PrintUserCard(User);
	}
	else
	{
		cout << "\nClient with [" << Username << "] is Not Found.\n";
	}
}

void PerformManageUsersMenueOption(enManageUsersMenueOptions ManageUsersMenueOptions, string Username)
{
	switch (ManageUsersMenueOptions)
	{
	case enManageUsersMenueOptions::eListUsers:
	{
		system("cls");
		ShowUsersList(UsersFileName);
		GoBackToManageUsersMenue(Username);
		break;
	}
	case enManageUsersMenueOptions::eAddNewUser:
	{
		system("cls");
		AddNewUsers();
		GoBackToManageUsersMenue(Username);
		break;
	}
	case enManageUsersMenueOptions::eDeleteUser:
	{
		system("cls");
		ShowDeleteUserScreen();
		GoBackToManageUsersMenue(Username);
		break;
	}
	case enManageUsersMenueOptions::eUpdateUser:
	{
		system("cls");
		ShowUpdateUserScreen();
		GoBackToManageUsersMenue(Username);
		break;
	}
	case enManageUsersMenueOptions::FindUser:
	{
		system("cls");
		ShowFindUserScreen();
		GoBackToManageUsersMenue(Username);
		break;
	}
	case enManageUsersMenueOptions::MainMenue:
	{
		ShowMainMenue(Username);
	}
	}
}

void ShowManageUsersMenue(string Username)
{
	system("cls");
	cout << "=============================================================\n";
	cout << "\t\tManage Users Menue Screen\n";
	cout << "=============================================================\n";
	cout << "\t[1] List Users.\n";
	cout << "\t[2] Add New User.\n";
	cout << "\t[3] Delete User.\n";
	cout << "\t[4] Update User.\n";
	cout << "\t[5] Find User.\n";
	cout << "\t[6] Main Menue.\n";
	cout << "=============================================================\n";
	PerformManageUsersMenueOption((enManageUsersMenueOptions)ReadManageUsersMenueChoice(), Username);
}

bool CheckUsernamePassword(string FileName, stLoginInfo Info, string delim="#//#")
{
	vector <stLoginInfo> Infos = ReadLoginInfoFromFile(FileName, delim);
	for (auto& Infot : Infos)
	{
		if (Infot.Username == Info.Username && Infot.Password == Info.Password)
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
	stLoginInfo LoginInfo = ReadLoginInfo();
	while (!CheckUsernamePassword(UsersFileName, LoginInfo))
	{
		cout << "Invalid Username/Password!\n";
		LoginInfo = ReadLoginInfo();

	}

	ShowMainMenue(LoginInfo.Username);

}

int main()
{
	Login();
	return 0;
}
                            