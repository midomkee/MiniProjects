# MiniProjects

Ten small programs from my C++, C and Python courses, grouped by language.
Each folder holds the original source and project files for one program.

## C++ (7)

* [`ClientRecordsAdmin`](C++/ClientRecordsAdmin/) - Client-records admin app: add, update, delete and find clients stored as #//#-delimited lines in Clients.txt, with account-number validation.
* [`ATMSystem`](C++/ATMSystem/) - ATM client session: login by account number and PIN, quick withdraw, normal withdraw, deposit and balance check, all against Clients.txt.
* [`BankSystem`](C++/BankSystem/) - Full bank system: separate Users.txt login with permissions, plus the client-management and transactions layer from the ATM projects.
* [`RockPaperScissors`](C++/RockPaperScissors/) - Console stone-paper-scissors game against the computer: 1-10 rounds, per-round winner, scoreboard, colored output and replay.
* [`MathQuizGame`](C++/MathQuizGame/) - Math quiz game: pick the question count, difficulty (easy/med/hard/mix) and operation (add/sub/mul/div/mix), get scored, then replay.
* [`CalculatorClass`](C++/CalculatorClass/) - Class-based calculator: a clsCalculator object holds a running result and applies add, subtract, multiply, divide and clear operations.
* [`DateFunctionsLibrary`](C++/DateFunctionsLibrary/) - Single-file date library (857 lines, 76 functions): leap years, month and year calendars, date arithmetic, date comparison, period overlap and number-to-text. It has no main(), so it needs a driver to run.

## C (2)

* [`GradeBookManager`](C/GradeBookManager/) - Menu-driven C program that keeps an array of student grades: add all, add one, show all, show one, edit and delete.
* [`EmployeeDirectory`](C/EmployeeDirectory/) - Same menu pattern as the grade book, rebuilt for employee records: add all, list all, show one, edit, exit.

## Python (1)

* [`AdventureGame`](Python/AdventureGame/) - Text adventure in Python: name entry, two story branches (abandoned palace, scary forest), random items, score, win/lose endings and replay.

## Notes

* Every source file is the original file, unchanged.
* The course helper headers (`Inputs.h`, `Operations.h`, `Outputs.h`) are included by ClientRecordsAdmin, ATMSystem
  and BankSystem. A copy of each header a project includes sits next to that project's source.
* `clsDate.h`, `clsString.h` and `clsPeriod.h` are libraries provided by the course, not written by me.
