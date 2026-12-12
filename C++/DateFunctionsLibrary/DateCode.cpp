#include <iostream>
#include <string>
#include <vector>
#include <ctime>

using namespace std;

struct stDate
{
    short Day = 0;
    short Month = 0;
    short Year = 0;
};

enum enDateCompare { Before = -1, Equal = 0, After = 1 };

// ==========================================
// 1. Basic Date & Calendar Helper Functions
// ==========================================

bool IsLeapYear(short year)
{
    return (year % 400 == 0 || (year % 4 == 0 && year % 100 != 0));
}

short GetTotalDaysInYear(short year)
{
    return IsLeapYear(year) ? 366 : 365;
}

int GetTotalHoursInYear(short year)
{
    return GetTotalDaysInYear(year) * 24;
}

long GetTotalMinutesInYear(short year)
{
    return GetTotalHoursInYear(year) * 60;
}

long long GetTotalSecondsInYear(short year)
{
    return GetTotalMinutesInYear(year) * 60;
}

short GetTotalDaysInMonth(short year, short month)
{
    short DaysInMonths[13] = { 0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
    return (month == 2 && IsLeapYear(year)) ? 29 : DaysInMonths[month];
}

int GetTotalHoursInMonth(short year, short month)
{
    return GetTotalDaysInMonth(year, month) * 24;
}

int GetTotalMinutesInMonth(short year, short month)
{
    return GetTotalHoursInMonth(year, month) * 60;
}

int GetTotalSecondsInMonth(short year, short month)
{
    return GetTotalMinutesInMonth(year, month) * 60;
}

short GetDayOfWeekOrder(short year, short month, short day = 1)
{
    short a = (14 - month) / 12;
    short y = year - a;
    short m = month + (12 * a) - 2;
    return (day + y + (y / 4) - (y / 100) + (y / 400) + ((31 * m) / 12)) % 7;
}

short GetDayOfWeekOrder(stDate Date)
{
    return GetDayOfWeekOrder(Date.Year, Date.Month, Date.Day);
}

string GetWeekDayName(short DayOfWeekOrder)
{
    string arrWeekDaysName[7] = { "Sun", "Mon", "Tue", "Wed", "Thu", "Fri", "Sat" };
    return arrWeekDaysName[DayOfWeekOrder];
}

string GetMonthShortName(short Month)
{
    string Months[13] = { "", "Jan", "Feb", "Mar", "Apr", "May", "Jun", "Jul", "Aug", "Sep", "Oct", "Nov", "Dec" };
    return Months[Month];
}

void PrintMonthCalendar(short Month, short Year)
{
    int NumberOfDays = GetTotalDaysInMonth(Year, Month);
    int current = GetDayOfWeekOrder(Year, Month, 1);

    printf("\n  _______________%s_______________\n\n", GetMonthShortName(Month).c_str());
    printf("  Sun  Mon  Tue  Wed  Thu  Fri  Sat\n");

    int i;
    for (i = 0; i < current; i++)
        printf("     ");

    for (int j = 1; j <= NumberOfDays; j++)
    {
        printf("%5d", j);

        if (++i == 7)
        {
            i = 0;
            printf("\n");
        }
    }

    printf("\n  _________________________________\n");
}

void PrintYearCalendar(int Year)
{
    printf("\n  ---------------------------------\n");
    printf("           Calendar - %d           \n", Year);
    printf("  ---------------------------------\n");

    for (int i = 1; i <= 12; i++)
    {
        PrintMonthCalendar(i, Year);
    }
}

// ==========================================
// 2. Day Order & Date Conversion Functions
// ==========================================

short GetNumberOfDaysFromTheBeginingOfTheYear(short year, short month, short day)
{
    short TotalDays = 0;
    for (short i = 1; i < month; i++)
    {
        TotalDays += GetTotalDaysInMonth(year, i);
    }
    return TotalDays + day;
}

short GetNumberOfDaysFromTheBeginingOfTheYear(stDate Date)
{
    return GetNumberOfDaysFromTheBeginingOfTheYear(Date.Year, Date.Month, Date.Day);
}

stDate GetDateFromDayOrderInYear(short DayOrderInYear, short year)
{
    short DaysInCurrentMonth = 0;
    for (short Month = 1; Month <= 12; Month++)
    {
        DaysInCurrentMonth = GetTotalDaysInMonth(year, Month);

        if (DayOrderInYear <= DaysInCurrentMonth)
        {
            return { DayOrderInYear, Month, year };
        }

        DayOrderInYear -= DaysInCurrentMonth;
    }
    return { 0, 0, year };
}

// ==========================================
// 3. System Date & Validation Checkers
// ==========================================

stDate GetSystemDate()
{
    stDate Date;
    time_t t = time(0);
    tm* now = localtime(&t);
    Date.Year = now->tm_year + 1900;
    Date.Month = now->tm_mon + 1;
    Date.Day = now->tm_mday;
    return Date;
}

bool IsValidDate(stDate Date)
{
    if (Date.Month < 1 || Date.Month > 12)
        return false;

    short DaysInMonth = GetTotalDaysInMonth(Date.Year, Date.Month);
    if (Date.Day < 1 || Date.Day > DaysInMonth)
        return false;

    return true;
}

bool IsLastDayInMonth(stDate Date)
{
    return (Date.Day == GetTotalDaysInMonth(Date.Year, Date.Month));
}

bool IsLastMonthInYear(short Month)
{
    return (Month == 12);
}

// ==========================================
// 4. Date Comparison Functions
// ==========================================

bool IsDate1BeforeDate2(stDate Date1, stDate Date2)
{
    return (Date1.Year < Date2.Year) ? true :
        (Date1.Year == Date2.Year) ? ((Date1.Month < Date2.Month) ? true :
            (Date1.Month == Date2.Month) ? (Date1.Day < Date2.Day) : false)
        : false;
}

bool IsDate1EqualDate2(stDate Date1, stDate Date2)
{
business:
    return ((Date1.Year == Date2.Year) && (Date1.Month == Date2.Month) && (Date1.Day == Date2.Day));
}

bool IsDate1AfterDate2(stDate Date1, stDate Date2)
{
    return (!IsDate1BeforeDate2(Date1, Date2) && !IsDate1EqualDate2(Date1, Date2));
}

enDateCompare CompareDates(stDate Date1, stDate Date2)
{
    if (IsDate1BeforeDate2(Date1, Date2))
        return enDateCompare::Before;

    if (IsDate1EqualDate2(Date1, Date2))
        return enDateCompare::Equal;

    return enDateCompare::After;
}

// ==========================================
// 5. Date Increment / Addition Operations
// ==========================================

stDate IncreaseDateByOneDay(stDate Date)
{
    if (IsLastDayInMonth(Date))
    {
        Date.Day = 1;
        if (IsLastMonthInYear(Date.Month))
        {
            Date.Month = 1;
            Date.Year++;
        }
        else
        {
            Date.Month++;
        }
    }
    else
    {
        Date.Day++;
    }
    return Date;
}

stDate IncreaseDateByXDays(stDate Date, short DaysToAdd)
{
    for (short i = 1; i <= DaysToAdd; i++)
    {
        Date = IncreaseDateByOneDay(Date);
    }
    return Date;
}

stDate IncreaseDateByOneWeek(stDate Date)
{
    for (short i = 1; i <= 7; i++)
    {
        Date = IncreaseDateByOneDay(Date);
    }
    return Date;
}

stDate IncreaseDateByXWeeks(stDate Date, short WeeksToAdd)
{
    for (short i = 1; i <= WeeksToAdd; i++)
    {
        Date = IncreaseDateByOneWeek(Date);
    }
    return Date;
}

stDate IncreaseDateByOneMonth(stDate Date)
{
    if (Date.Month == 12)
    {
        Date.Month = 1;
        Date.Year++;
    }
    else
    {
        Date.Month++;
    }

    short NumberOfDaysInCurrentMonth = GetTotalDaysInMonth(Date.Year, Date.Month);
    if (Date.Day > NumberOfDaysInCurrentMonth)
    {
        Date.Day = NumberOfDaysInCurrentMonth;
    }
    return Date;
}

stDate IncreaseDateByXMonths(stDate Date, short MonthsToAdd)
{
    for (short i = 1; i <= MonthsToAdd; i++)
    {
        Date = IncreaseDateByOneMonth(Date);
    }
    return Date;
}

stDate IncreaseDateByOneYear(stDate Date)
{
    Date.Year++;
    short NumberOfDaysInCurrentMonth = GetTotalDaysInMonth(Date.Year, Date.Month);
    if (Date.Day > NumberOfDaysInCurrentMonth)
    {
        Date.Day = NumberOfDaysInCurrentMonth;
    }
    return Date;
}

stDate IncreaseDateByXYears(stDate Date, short YearsToAdd)
{
    for (short i = 1; i <= YearsToAdd; i++)
    {
        Date = IncreaseDateByOneYear(Date);
    }
    return Date;
}

stDate IncreaseDateByXYearsFaster(stDate Date, short YearsToAdd)
{
    Date.Year += YearsToAdd;
    short NumberOfDaysInCurrentMonth = GetTotalDaysInMonth(Date.Year, Date.Month);
    if (Date.Day > NumberOfDaysInCurrentMonth)
    {
        Date.Day = NumberOfDaysInCurrentMonth;
    }
    return Date;
}

stDate IncreaseDateByOneDecade(stDate Date)
{
    return IncreaseDateByXYearsFaster(Date, 10);
}

stDate IncreaseDateByXDecades(stDate Date, short DecadesToAdd)
{
    for (short i = 1; i <= DecadesToAdd; i++)
    {
        Date = IncreaseDateByOneDecade(Date);
    }
    return Date;
}

stDate IncreaseDateByXDecadesFaster(stDate Date, short DecadesToAdd)
{
    Date.Year += DecadesToAdd * 10;
    short NumberOfDaysInCurrentMonth = GetTotalDaysInMonth(Date.Year, Date.Month);
    if (Date.Day > NumberOfDaysInCurrentMonth)
    {
        Date.Day = NumberOfDaysInCurrentMonth;
    }
    return Date;
}

stDate IncreaseDateByOneCentury(stDate Date)
{
    return IncreaseDateByXDecadesFaster(Date, 10);
}

stDate IncreaseDateByXCenturiesFaster(stDate Date, short CenturiesToAdd)
{
    Date.Year += CenturiesToAdd * 100;
    short NumberOfDaysInCurrentMonth = GetTotalDaysInMonth(Date.Year, Date.Month);
    if (Date.Day > NumberOfDaysInCurrentMonth)
    {
        Date.Day = NumberOfDaysInCurrentMonth;
    }
    return Date;
}

stDate IncreaseDateByOneMillennium(stDate Date)
{
    return IncreaseDateByXCenturiesFaster(Date, 10);
}

// ==========================================
// 6. Date Decrement / Subtraction Operations
// ==========================================

stDate DecreaseDateByOneDay(stDate Date)
{
    if (Date.Day == 1)
    {
        if (Date.Month == 1)
        {
            Date.Month = 12;
            Date.Year--;
        }
        else
        {
            Date.Month--;
        }
        Date.Day = GetTotalDaysInMonth(Date.Year, Date.Month);
    }
    else
    {
        Date.Day--;
    }
    return Date;
}

stDate DecreaseDateByXDays(stDate Date, short DaysToRemove)
{
    for (short i = 1; i <= DaysToRemove; i++)
    {
        Date = DecreaseDateByOneDay(Date);
    }
    return Date;
}

stDate DecreaseDateByOneWeek(stDate Date)
{
    for (short i = 1; i <= 7; i++)
    {
        Date = DecreaseDateByOneDay(Date);
    }
    return Date;
}

stDate DecreaseDateByXWeeks(stDate Date, short WeeksToRemove)
{
    for (short i = 1; i <= WeeksToRemove; i++)
    {
        Date = DecreaseDateByOneWeek(Date);
    }
    return Date;
}

stDate DecreaseDateByOneMonth(stDate Date)
{
    if (Date.Month == 1)
    {
        Date.Month = 12;
        Date.Year--;
    }
    else
    {
        Date.Month--;
    }

    short NumberOfDaysInCurrentMonth = GetTotalDaysInMonth(Date.Year, Date.Month);
    if (Date.Day > NumberOfDaysInCurrentMonth)
    {
        Date.Day = NumberOfDaysInCurrentMonth;
    }
    return Date;
}

stDate DecreaseDateByXMonths(stDate Date, short MonthsToRemove)
{
    for (short i = 1; i <= MonthsToRemove; i++)
    {
        Date = DecreaseDateByOneMonth(Date);
    }
    return Date;
}

stDate DecreaseDateByOneYear(stDate Date)
{
    Date.Year--;
    short NumberOfDaysInCurrentMonth = GetTotalDaysInMonth(Date.Year, Date.Month);
    if (Date.Day > NumberOfDaysInCurrentMonth)
    {
        Date.Day = NumberOfDaysInCurrentMonth;
    }
    return Date;
}

stDate DecreaseDateByXYears(stDate Date, short YearsToRemove)
{
    for (short i = 1; i <= YearsToRemove; i++)
    {
        Date = DecreaseDateByOneYear(Date);
    }
    return Date;
}

stDate DecreaseDateByXYearsFaster(stDate Date, short YearsToRemove)
{
    Date.Year -= YearsToRemove;
    short NumberOfDaysInCurrentMonth = GetTotalDaysInMonth(Date.Year, Date.Month);
    if (Date.Day > NumberOfDaysInCurrentMonth)
    {
        Date.Day = NumberOfDaysInCurrentMonth;
    }
    return Date;
}

stDate DecreaseDateByOneDecade(stDate Date)
{
    return DecreaseDateByXYearsFaster(Date, 10);
}

stDate DecreaseDateByXDecades(stDate Date, short DecadesToRemove)
{
    for (short i = 1; i <= DecadesToRemove; i++)
    {
        Date = DecreaseDateByOneDecade(Date);
    }
    return Date;
}

stDate DecreaseDateByXDecadesFaster(stDate Date, short DecadesToRemove)
{
    Date.Year -= DecadesToRemove * 10;
    short NumberOfDaysInCurrentMonth = GetTotalDaysInMonth(Date.Year, Date.Month);
    if (Date.Day > NumberOfDaysInCurrentMonth)
    {
        Date.Day = NumberOfDaysInCurrentMonth;
    }
    return Date;
}

stDate DecreaseDateByOneCentury(stDate Date)
{
    return DecreaseDateByXDecadesFaster(Date, 10);
}

stDate DecreaseDateByXCenturiesFaster(stDate Date, short CenturiesToRemove)
{
    Date.Year -= CenturiesToRemove * 100;
    short NumberOfDaysInCurrentMonth = GetTotalDaysInMonth(Date.Year, Date.Month);
    if (Date.Day > NumberOfDaysInCurrentMonth)
    {
        Date.Day = NumberOfDaysInCurrentMonth;
    }
    return Date;
}

stDate DecreaseDateByOneMillennium(stDate Date)
{
    return DecreaseDateByXCenturiesFaster(Date, 10);
}

// ==========================================
// 7. Workdays & Vacation Calculations
// ==========================================

bool IsEndOfWeek(stDate Date)
{
    return GetDayOfWeekOrder(Date) == 6;
}

bool IsWeekEnd(stDate Date)
{
    short DayOfWeekOrder = GetDayOfWeekOrder(Date);
    return (DayOfWeekOrder == 5 || DayOfWeekOrder == 6);
}

bool IsBusinessDay(stDate Date)
{
    return !IsWeekEnd(Date);
}

short GetDaysUntilEndOfWeek(stDate Date)
{
    return 6 - GetDayOfWeekOrder(Date);
}

void SwapTwoDates(stDate& Date1, stDate& Date2)
{
    stDate Temp = Date1;
    Date1 = Date2;
    Date2 = Temp;
}

int GetDiffInDaysBetWeenTwoDates(stDate Date1, stDate Date2, bool IncludeEndDay = false)
{
    short SwapFlagValue = 1;
    if (!IsDate1BeforeDate2(Date1, Date2) && !IsDate1EqualDate2(Date1, Date2))
    {
        SwapTwoDates(Date1, Date2);
        SwapFlagValue = -1;
    }

    int DaysDiff = 0;
    while (IsDate1BeforeDate2(Date1, Date2))
    {
        DaysDiff++;
        Date1 = IncreaseDateByOneDay(Date1);
    }

    return IncludeEndDay ? (DaysDiff + 1) * SwapFlagValue : DaysDiff * SwapFlagValue;
}

short GetDaysUntilEndOfMonth(stDate Date)
{
    stDate EndOfMonthDate = Date;
    EndOfMonthDate.Day = GetTotalDaysInMonth(Date.Year, Date.Month);
    return GetDiffInDaysBetWeenTwoDates(Date, EndOfMonthDate, true);
}

short GetDaysUntilEndOfYear(stDate Date)
{
    stDate EndOfYearDate = { 31, 12, Date.Year };
    return GetDiffInDaysBetWeenTwoDates(Date, EndOfYearDate, true);
}

short GetVacationDays(stDate VacationStart, stDate VacationEnd)
{
    short Counter = 0;
    while (IsDate1BeforeDate2(VacationStart, VacationEnd))
    {
        if (IsBusinessDay(VacationStart))
        {
            Counter++;
        }
        VacationStart = IncreaseDateByOneDay(VacationStart);
    }
    return Counter;
}

stDate CalculateVacationReturnDate(stDate VacationStart, short VacationDays)
{
    short WeekEndCounter = 0;
    while (IsWeekEnd(VacationStart))
    {
        VacationStart = IncreaseDateByOneDay(VacationStart);
    }

    for (short i = 1; i <= VacationDays + WeekEndCounter; i++)
    {
        if (IsWeekEnd(VacationStart))
            WeekEndCounter++;

        VacationStart = IncreaseDateByOneDay(VacationStart);
    }

    while (IsWeekEnd(VacationStart))
    {
        VacationStart = IncreaseDateByOneDay(VacationStart);
    }

    return VacationStart;
}

// ==========================================
// 8. Date Periods & Overlap Operations
// ==========================================

struct stPeriod
{
    stDate StartDate;
    stDate EndDate;
};

bool IsOverlapPeriods(stPeriod Period1, stPeriod Period2)
{
    if (CompareDates(Period2.EndDate, Period1.StartDate) == enDateCompare::Before ||
        CompareDates(Period2.StartDate, Period1.EndDate) == enDateCompare::After)
        return false;
    else
        return true;
}

int GetPeriodLengthInDays(stPeriod Period, bool IncludeEndDate = false)
{
    return GetDiffInDaysBetWeenTwoDates(Period.StartDate, Period.EndDate, IncludeEndDate);
}

bool IsDateInPeriod(stPeriod Period, stDate Date)
{
    return !(CompareDates(Date, Period.StartDate) == enDateCompare::Before ||
        CompareDates(Date, Period.EndDate) == enDateCompare::After);
}

int CountOverlapDays(stPeriod Period1, stPeriod Period2)
{
    int Period1Length = GetPeriodLengthInDays(Period1, true);
    int Period2Length = GetPeriodLengthInDays(Period2, true);
    int OverlapDays = 0;

    if (!IsOverlapPeriods(Period1, Period2))
        return 0;

    if (Period1Length < Period2Length)
    {
        while (IsDate1BeforeDate2(Period1.StartDate, Period1.EndDate))
        {
            if (IsDateInPeriod(Period2, Period1.StartDate))
                OverlapDays++;

            Period1.StartDate = IncreaseDateByOneDay(Period1.StartDate);
        }
        if (IsDateInPeriod(Period2, Period1.EndDate))
            OverlapDays++;
    }
    else
    {
        while (IsDate1BeforeDate2(Period2.StartDate, Period2.EndDate))
        {
            if (IsDateInPeriod(Period1, Period2.StartDate))
                OverlapDays++;

            Period2.StartDate = IncreaseDateByOneDay(Period2.StartDate);
        }
        if (IsDateInPeriod(Period1, Period2.EndDate))
            OverlapDays++;
    }

    return OverlapDays;
}

// ==========================================
// 9. String Formatting & Parsing Operations
// ==========================================

vector<string> SplitString(string S1, string Delim)
{
    vector<string> vString;
    short pos = 0;
    string sWord;

    while ((pos = S1.find(Delim)) != std::string::npos)
    {
        sWord = S1.substr(0, pos);
        if (sWord != "")
        {
            vString.push_back(sWord);
        }
        S1.erase(0, pos + Delim.length());
    }

    if (S1 != "")
    {
        vString.push_back(S1);
    }

    return vString;
}

stDate StringToDate(string DateString)
{
    stDate Date;
    vector<string> vDate = SplitString(DateString, "/");
    Date.Day = stoi(vDate[0]);
    Date.Month = stoi(vDate[1]);
    Date.Year = stoi(vDate[2]);
    return Date;
}

string ReplaceWordInString(string S1, string StringToReplace, string sRepalceTo)
{
    short pos = S1.find(StringToReplace);
    while (pos != std::string::npos)
    {
        S1 = S1.replace(pos, StringToReplace.length(), sRepalceTo);
        pos = S1.find(StringToReplace);
    }
    return S1;
}

string DateToString(stDate Date)
{
    return to_string(Date.Day) + "/" + to_string(Date.Month) + "/" + to_string(Date.Year);
}

string FormatDate(stDate Date, string DateFormat = "dd/mm/yyyy")
{
    string FormattedDateString = "";
    FormattedDateString = ReplaceWordInString(DateFormat, "dd", to_string(Date.Day));
    FormattedDateString = ReplaceWordInString(FormattedDateString, "mm", to_string(Date.Month));
    FormattedDateString = ReplaceWordInString(FormattedDateString, "yyyy", to_string(Date.Year));
    return FormattedDateString;
}

// ==========================================
// 10. Number To Text Function
// ==========================================

string ConverDtNumToText(long long Num)
{
    if (Num == 0)
    {
        return "";
    }

    static const string NumbersFrom1To19[] = {
        "",        "One",       "Two",      "Three",    "Four",
        "Five",    "Six",       "Seven",    "Eight",    "Nine",
        "Ten",     "Eleven",    "Twelve",   "Thirteen", "Fourteen",
        "Fifteen", "Sixteen",   "Seventeen","Eighteen", "Nineteen"
    };

    static const string Tens[] = {
        "", "", "Twenty", "Thirty", "Forty", "Fifty", "Sixty", "Seventy", "Eighty", "Ninety"
    };

    if (Num >= 1 && Num <= 19)
    {
        return NumbersFrom1To19[Num];
    }

    if (Num >= 20 && Num <= 99)
    {
        string remainder = ConvertNumToText(Num % 10);
        return Tens[Num / 10] + (remainder.empty() ? "" : " " + remainder);
    }

    if (Num >= 100 && Num <= 999)
    {
        string remainder = ConvertNumToText(Num % 100);
        return ConvertNumToText(Num / 100) + " Hundred" + (remainder.empty() ? "" : " " + remainder);
    }

    if (Num >= 1000 && Num <= 999999)
    {
        string remainder = ConvertNumToText(Num % 1000);
        return ConvertNumToText(Num / 1000) + " Thousand" + (remainder.empty() ? "" : " " + remainder);
    }

    if (Num >= 1000000 && Num <= 999999999)
    {
        string remainder = ConvertNumToText(Num % 1000000);
        return ConvertNumToText(Num / 1000000) + " Million" + (remainder.empty() ? "" : " " + remainder);
    }

    if (Num >= 1000000000 && Num <= 999999999999LL)
    {
        string remainder = ConvertNumToText(Num % 1000000000);
        return ConvertNumToText(Num / 1000000000) + " Billion" + (remainder.empty() ? "" : " " + remainder);
    }

    if (Num >= 1000000000000LL && Num <= 999999999999999LL)
    {
        string remainder = ConvertNumToText(Num % 1000000000000LL);
        return ConvertNumToText(Num / 1000000000000LL) + " Trillion" + (remainder.empty() ? "" : " " + remainder);
    }

    if (Num >= 1000000000000000LL && Num <= 999999999999999999LL)
    {
        string remainder = ConvertNumToText(Num % 1000000000000000LL);
        return ConvertNumToText(Num / 1000000000000000LL) + " Quadrillion" + (remainder.empty() ? "" : " " + remainder);
    }

    return "";
}