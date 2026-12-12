#pragma once
#include <iostream>
#include <limits>
using namespace std;

namespace in
{
    
    int ReadPositiveNumber(string Message)
    {
        int Number = 0;
        do
        {
            cout << Message << endl;
            cin >> Number;
        } while (Number <= 0);

        return Number;
    }
    
    int Read0Or1(string Message)
    {
        int Number = 0;
        do
        {
            cout << Message << endl;
            cin >> Number;
        } while (Number < 0 || Number > 1);
        return Number;
    }

    void ReadArrayElements(int arr[], int n)
    {
        for (int i = 0; i < n; i++)
        {
            cout << "Enter Element " << i + 1 << ": ";
            cin >> arr[i];
        }
    }

    int ReadIntegerNumber()
    {
        int Number;
        cout << "Please enter a number?" << endl;
        cin >> Number;
        while (cin.fail())
        {
            cin.clear();
            cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

            cout << "Invalid Number. Enter a Valid one:" << endl;
            cin >> Number;
        }
        return Number;
    }

    float ReadFloatNumber()
    {
        float Number;
        cout << "Please enter a number?" << endl;
        cin >> Number;
        while (cin.fail())
        {
            cin.clear();
            cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

            cout << "Invalid Number. Enter a Valid one:" << endl;
            cin >> Number;
        }
        return Number;
    }

    string ReadString()
    {
        string S1;
        cout << "Please Enter Your String?\n";
        getline(cin, S1);
        return S1;
    }

    char ReadChar()
    {
        char Ch1;
        cout << "Please Enter a Character?\n";
        cin >> Ch1;
        return Ch1;
    }



}