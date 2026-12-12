#include <iostream>
using namespace std;

class clsCalculator
{
private:
	enum enOp
	{
		eAdd = 1, eSub = 2, eMult = 3, eDivide = 4, eClear = 5
	};
	
	float Number = 1;
	enOp Op;
	float Result = 0;
	
	string Operation(enOp Op)
	{
		switch (Op)
		{
		case enOp::eAdd:
			return "Adding";
		case enOp::eSub:
			return "Subtracting";
		case enOp::eMult:
			return "Multiplying";
		case enOp::eDivide:
			return "Dividing";
		case enOp::eClear:
			return "Clear";
		}
	}

public:
	void Add(int Num)
	{
		Op = enOp::eAdd;
		Number = Num;
		Result += Num;
	}

	void Subtract(int Num)
	{
		Op = enOp::eSub;
		Number = Num;
		Result -= Num;
	}
	
	void Multiply(int Num)
	{
		Op = enOp::eMult;
		Number = Num;
		Result *= Num;
	}
	
	void Divide(int Num)
	{
		Op = enOp::eDivide;
		if (Num!=0)
		{
			Number = Num;
			Result /= Num;
		}
		else
		{
			Num = 1;
			Number = Num;
			Result /= Num;
		}
	}

	void Clear()
	{
		Op = enOp::eClear;
		Number = 0;
		Result = 0;
	}

	void PrintResult()
	{
		cout << "Result After " << Operation(Op) << " " << Number << " is: " << Result << endl;
	}

};

int main()
{
	clsCalculator Calculator1;
	
	Calculator1.Add(10);
	Calculator1.PrintResult();

	Calculator1.Subtract(5);
	Calculator1.PrintResult();
	
	Calculator1.Multiply(10);
	Calculator1.PrintResult();
	
	Calculator1.Divide(0);
	Calculator1.PrintResult();
	
	Calculator1.Divide(5);
	Calculator1.PrintResult();
	
	Calculator1.Clear();
	Calculator1.PrintResult();

	return 0;
}
