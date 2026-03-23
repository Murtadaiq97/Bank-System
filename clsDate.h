#pragma warning(disable : 4996)
#pragma once
#include <iostream>
#include <vector>
#include <string>
#include "clsString.h"

using namespace std;

class clsDate
{
private:
	short _Day = 1;
	short _Month = 1;
	short _Year = 1900;

public:

	clsDate()
	{
		time_t t = time(0);
		tm* now = localtime(&t);

		_Day = now->tm_mday;
		_Month = now->tm_mon + 1;
		_Year = now->tm_year + 1900;

	}
	clsDate(short Day, short Month, short Year)
	{
		_Day = Day;
		_Month = Month;
		_Year = Year;
	}
	clsDate(string sDate)
	{
		vector <string> vDate = clsString::Split(sDate, "/");

		_Day = stoi(vDate[0]);
		_Month = stoi(vDate[1]);
		_Year = stoi(vDate[3]);
	}
	clsDate(short DateOrderInYear, short Year)
	{

		clsDate Date;
		Date = GetDateFromDayOrderInYear(DateOrderInYear, Year);

		_Day = Date._Day;
		_Month = Date._Month;
		_Year = Date._Year;
	}
	void SetDay(short Day)
	{
		_Day = Day;
	}
	short GetDay()
	{
		return _Day;
	}
	_declspec(property(get = GetDay, put = SetDay)) short Day;

	void SetMonth(short Month)
	{
		_Month = Month;
	}
	short GetMonth()
	{
		return _Month;
	}
	_declspec(property(get = GetMonth, put = SetMonth)) short Month;

	void SetYear(short Year)
	{
		_Year = Year;
	}
	short GetYear()
	{
		return _Year;
	}
	_declspec(property(get = GetYear, put = SetYear)) short Year;

	void Print()
	{
		cout << DateToString() << endl;
	}

	static string  GetSystemDate()
	{
		string AMPM;

		time_t t = time(0);
		tm* now = localtime(&t);

		short Day, Month, Year, Hour, Minute, Second;

		Year = now->tm_year + 1900;
		Month = now->tm_mon + 1;
		Day = now->tm_mday;
		Hour = now->tm_hour;
		Minute = now->tm_min;
		Second = now->tm_sec;

		if (Hour == 0)
		{
			Hour = 12;
			AMPM = "AM";
		}

		else if (Hour < 12)
		{

		    AMPM = "AM";
		}

		else if (Hour == 12) 
		{
			AMPM = "PM";
		}

		else 
		{
			Hour -= 12;
			AMPM = "PM";
		}

		return to_string(Year) + "/" + to_string(Month) + "/" + to_string(Day)
			+ " _ " + to_string(Hour) + ":" + to_string(Minute) 
			+ ":" + to_string(Second) + " (" + AMPM + ")";
	}


	static bool IsValidDate(clsDate Date)
	{
		if (Date._Month < 1 || Date._Month > 12)
			return false;

		short DayInMonth = NumberOfDaysInMonth(Date._Month, Date._Year);
		if (Date._Day > DayInMonth)
			return false;
		return true;
	}

	bool IsValid()
	{
		return IsValidDate(*this);
	}

	static string DateToString(clsDate Date)
	{
		return to_string(Date._Day) + "/" + to_string(Date._Month) + "/" + to_string(Date._Year);
	}

	string DateToString()
	{
		return DateToString(*this);
	}

	static bool IsLeapYear(short Year)
	{
		return ((Year % 4 == 0) && (Year % 100 != 0)) || (Year % 400 == 0);
	}

	bool IsLeapYear()
	{
		IsLeapYear(_Year);
	}

	static short NumberOfDaysInAYear(short Year)
	{
		return  IsLeapYear(Year) ? 365 : 364;
	}

	short NumberOfDaysInAYear()
	{
		return  NumberOfDaysInAYear(_Year);
	}

	static short NumberOfHoursInAYear(short Year)
	{
		return  NumberOfDaysInAYear(Year) * 24;
	}

	short NumberOfHoursInAYear()
	{
		return  NumberOfHoursInAYear(_Year);
	}

	static int NumberOfMinutesInAYear(short Year)
	{
		return  NumberOfHoursInAYear(Year) * 60;
	}

	int NumberOfMinutesInAYear()
	{
		return  NumberOfMinutesInAYear(_Year);
	}

	static int NumberOfSecondsInAYear(short Year)
	{
		return  NumberOfMinutesInAYear(Year) * 60;
	}

	int NumberOfSecondsInAYear()
	{
		return  NumberOfSecondsInAYear();
	}

	static short NumberOfDaysInMonth(short Month, short Year)
	{
		if (Month < 1 || Month > 12)
			return 0;
		short arrNomberOfDay[12] = { 31, 28, 31, 30, 31, 30 ,31, 31, 30, 31, 30, 31 };
		return ((Month == 2) ? ((IsLeapYear(Year)) ? 29 : 28) : arrNomberOfDay[Month - 1]);

	}

	short NumberOfDaysInMonth()
	{
		return NumberOfDaysInMonth(_Month, _Year);
	}

	static short NumberOfHoursInAMonth(short Month, short Year)
	{
		return  NumberOfDaysInMonth(Month, Year) * 24;
	}

	short NumberOfHoursInAMonth()
	{
		return  NumberOfDaysInMonth(_Month, _Year) * 24;
	}

	static int NumberOfMinutesInAMonth(short Month, short Year)
	{
		return  NumberOfHoursInAMonth(Month, Year) * 60;
	}

	int NumberOfMinutesInAMonth()
	{
		return  NumberOfHoursInAMonth(_Month, _Year) * 60;
	}

	static int NumberOfSecondsInAMonth(short Month, short Year)
	{
		return  NumberOfMinutesInAMonth(Month, Year) * 60;
	}

	int NumberOfSecondsInAMonth()
	{
		return  NumberOfMinutesInAMonth(_Month, _Year) * 60;
	}

	static short DayOfWeekOrder(short Day, short Month, short Year)
	{
		short a, y, m;
		a = (14 - Month) / 12;
		y = Year - a;
		m = Month + (12 * a) - 2;

		return (Day + y + (y / 4) - (y / 100) + (y / 400) + ((31 * m) / 12)) % 7;

	}

	short DayOfWeekOrder()
	{
		return DayOfWeekOrder(_Day, _Month, _Year);
	}

	static string DayShortName(short NumberOfDay)
	{
		string arr[7] = { "Sun", "Mon", "Tue", "Wed", "Thu", "Fri", "Sat" };
		return arr[NumberOfDay];
	}

	static string DayShortName(short Day, short Month, short Year)
	{
		string arrDayNames[] = { "Sun" ,"Mon" ,"Tue" ,"Wed" ,"Thu" ,"Fri" ,"Sat" };
		return arrDayNames[DayOfWeekOrder(Day, Month, Year)];
	}

	string DayShortName()
	{
		string arrDayNames[] = { "Sun", "Mon" ,"Tue" ,"Wed" ,"Thu" ,"Fri" ,"Sat" };
		return arrDayNames[DayOfWeekOrder(_Day, _Month, _Year)];
	}
	static string MonthShortName(short NumberOfMonth)
	{
		string arr[12] = { "jan", "Feb", "Mar",
						   "Apr", "May", "Jun",
						   "Jul", "Aug", "Sep",
						   "Oct", "Nov", "Dec" };

		return arr[NumberOfMonth - 1];
	}
	string MonthShortName()
	{
		MonthShortName(_Month);
	}

	static void PrintMonthCalender(short Month, short Year)
	{
		short Currend = DayOfWeekOrder(1, Month, Year);
		short NumberOfDay = NumberOfDaysInMonth(Month, Year);

		printf("__________________%s________________\n\n", MonthShortName(Month).c_str());
		printf("   Sun  Mon  Tue  Wed  Thu  Fri  Sat\n");
		short i;
		for (i = 0; i < Currend; i++)
			printf("     ");
		for (short j = 1; j <= NumberOfDay; j++)
		{
			printf("%5d", j);
			if (++i == 7)
			{
				i = 0;
				printf("\n");
			}

		}
		printf("\n_____________________________________\n");
	}

	void PrintMonthCalender()
	{
		PrintMonthCalender(_Month, _Year);
	}

	static void PrintYearCalendar(short Year)
	{
		printf("\n\n______________________________________\n\n");
		printf("              Calendar - %d          ", Year);
		printf("\n\n______________________________________\n\n");

		for (short i = 1; i <= 12; i++)
		{
			PrintMonthCalender(i, Year);
		}

	}

	void PrintYearCalendar()
	{

		PrintYearCalendar(_Year);
	}

	static short NumberOfDayFromBeginOfTheYear(short Day, short Month, short Year)
	{
		int TotalDayInTheYear = 0;
		for (short i = 1; i < Month; i++)
		{
			TotalDayInTheYear += NumberOfDaysInMonth(i, Year);
		}
		TotalDayInTheYear += Day;
		return TotalDayInTheYear;
	}

	short NumberOfDayFromBeginOfTheYear()
	{
		NumberOfDayFromBeginOfTheYear(_Day, _Month, Year);
	}

	static clsDate GetDateFromDayOrderInYear(short DateOrderInYear, short Year)
	{
		clsDate Date;
		short RemainingsDay = DateOrderInYear;
		short MonthOfDay = 0;

		Date._Year = Year;
		Date._Month = 1;

		while (true)
		{
			MonthOfDay = NumberOfDaysInMonth(Date._Month, Year);

			if (RemainingsDay > MonthOfDay)
			{
				RemainingsDay -= MonthOfDay;
				Date._Month++;
			}
			else
			{
				Date._Day = RemainingsDay;
				break;
			}

		}
		return Date;
	}

	clsDate AddDayToDate(short Day)
	{
		short RemainingsDay = Day + NumberOfDayFromBeginOfTheYear(_Day, _Month, _Year);
		short MonthDay = 0;

		_Month = 1;

		while (true)
		{
			MonthDay = NumberOfDaysInMonth(_Month, _Year);

			if (RemainingsDay > MonthDay)
			{

				RemainingsDay -= MonthDay;
				_Month++;

				if (_Month > 12)
				{
					_Month = 1;
					_Year++;
				}

			}
			else
			{
				_Day = RemainingsDay;
				break;
			}
		}
		return *this;

	}

	static bool IsDate1BeforeDate2(clsDate Date1, clsDate Date2)
	{
		return (Date1._Year < Date2._Year) ? true : ((Date1._Year == Date2._Year) ? ((Date1._Month < Date2._Month) ? true : ((Date1._Month == Date2._Month) ? ((Date1._Day < Date2._Day) ? true : false) : false)) : false);
	}

	bool IsDate1BeforeDate2(clsDate Date2)
	{
		return IsDate1BeforeDate2(*this, Date2);
	}

	static bool IsDate1EquelsToDate2(clsDate Date1, clsDate Date2)
	{
		return ((Date1._Year == Date2._Year) ? ((Date1._Month == Date1._Month) ? ((Date1._Day == Date2._Day) ? true : false) : false) : false);
	}

	bool IsDate1EquelsToDate2(clsDate Date2)
	{
		return IsDate1EquelsToDate2(*this, Date2);
	}

	static bool IsLastDayInMonth(clsDate Date)
	{
		return ((Date._Day == NumberOfDaysInMonth(Date._Month, Date._Year)) ? true : false);
	}

	bool IsLastDayInMonth()
	{
		return IsLastDayInMonth(*this);
	}

	static bool IsLastMonthInYear(clsDate Date)
	{
		return (Date._Month == 12) ? true : false;
	}

	bool IsLastMonthInYear()
	{
		return IsLastMonthInYear(*this);
	}

	static clsDate IncreaseDateByOneDay(clsDate Date)
	{
		if (IsLastDayInMonth(Date))
		{
			if (IsLastMonthInYear(Date))
			{
				Date._Day = 1;
				Date._Month = 1;
				Date._Year++;
			}
			else
			{
				Date._Day = 1;
				Date._Month++;
			}
		}
		else
		{
			Date._Day++;
		}
		return Date;
	}

	clsDate IncreaseDateByOneDay()
	{
		*this = IncreaseDateByOneDay(*this);
	}

	static void  SwapDates(clsDate& Date1, clsDate& Date2)
	{
		clsDate TempDate;

		TempDate = Date1;
		Date1 = Date2;
		Date2 = TempDate;

	}

	static int GetDifferenceInDay(clsDate Date1, clsDate Date2, bool IncludeEndDay = false)
	{
		int Days = 0;
		short SwapFlagValeu = 1;
		if (!IsDate1BeforeDate2(Date1, Date2))
		{
			SwapDates(Date1, Date2);
			SwapFlagValeu = -1;
		}
		while (IsDate1BeforeDate2(Date1, Date2))
		{
			Days++;
			Date1 = IncreaseDateByOneDay(Date1);
		}
		return IncludeEndDay ? ++Days * SwapFlagValeu : Days * SwapFlagValeu;

	}

	int GetDifferenceInDay(clsDate Date2, bool IncludeEndDay = false)
	{
		return GetDifferenceInDay(*this, Date2, IncludeEndDay);
	}
	static short CalculateMyAgeInDays(clsDate DateOfBirth)
	{
		return GetDifferenceInDay(DateOfBirth, clsDate::GetSystemDate(), true);
	}

	static clsDate IncreaseDateByOneWeek(clsDate& Date)
	{
		for (int i = 1; i <= 7; i++)
		{
			Date = IncreaseDateByOneDay(Date);
		}
		return Date;
	}

	void IncreaseDateByOneWeek()
	{
		IncreaseDateByOneWeek(*this);
	}

	clsDate IncreaseDateByXWeeks(short Weeks, clsDate& Date)
	{
		for (short i = 1; i <= Weeks; i++)
		{
			Date = IncreaseDateByOneWeek(Date);
		}
		return Date;
	}

	void IncreaseDateByXWeeks(short Weeks)
	{
		IncreaseDateByXWeeks(Weeks, *this);
	}

	clsDate IncreaseDateByOneMonth(clsDate& Date)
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
		//last check day in date should not exceed max days in the current month 
		// example if date is 31/1/2022 increasing one month should not be 31/2/2022, it should // be 28/2/2022 
		short NumberOfDaysInCurrentMonth = NumberOfDaysInMonth(Date.Month, Date.Year);

		if (Date.Day > NumberOfDaysInCurrentMonth)
		{
			Date.Day = NumberOfDaysInCurrentMonth;
		}
		return Date;
	}

	void IncreaseDateByOneMonth()
	{
		IncreaseDateByOneMonth(*this);
	}

	clsDate IncreaseDateByXDays(short Days, clsDate& Date)
	{
		for (short i = 1; i <= Days; i++)
		{
			Date = IncreaseDateByOneDay(Date);
		}
		return Date;
	}

	void IncreaseDateByXDays(short Days)
	{
		IncreaseDateByXDays(Days, *this);
	}

	clsDate IncreaseDateByXMonths(short Months, clsDate& Date)
	{
		for (short i = 1; i <= Months; i++)
		{
			Date = IncreaseDateByOneMonth(Date);
		}
		return Date;
	}

	void IncreaseDateByXMonths(short Months)
	{
		IncreaseDateByXMonths(Months, *this);
	}

	static clsDate IncreaseDateByOneYear(clsDate& Date)
	{
		Date.Year++;
		return Date;
	}

	void IncreaseDateByOneYear()
	{
		IncreaseDateByOneYear(*this);
	}

	clsDate IncreaseDateByXYears(short Years, clsDate& Date)
	{
		Date.Year += Years;
		return Date;
	}

	void IncreaseDateByXYears(short Years)
	{
		IncreaseDateByXYears(Years);
	}

	clsDate IncreaseDateByOneDecade(clsDate& Date)
	{
		//Period of 10 years 
		Date.Year += 10;
		return Date;
	}

	void IncreaseDateByOneDecade()
	{
		IncreaseDateByOneDecade(*this);
	}

	clsDate IncreaseDateByXDecades(short Decade, clsDate& Date)
	{
		Date.Year += Decade * 10;
		return Date;
	}

	void IncreaseDateByXDecades(short Decade)
	{
		IncreaseDateByXDecades(Decade, *this);
	}

	clsDate IncreaseDateByOneCentury(clsDate& Date)
	{
		//Period of 100 years 

		Date.Year += 100;
		return Date;
	}

	void IncreaseDateByOneCentury()
	{
		IncreaseDateByOneCentury(*this);
	}

	clsDate IncreaseDateByOneMillennium(clsDate& Date)
	{
		//Period of 1000 years 

		Date.Year += 1000;
		return Date;
	}

	clsDate IncreaseDateByOneMillennium()
	{
		IncreaseDateByOneMillennium(*this);
	}

	static clsDate DecreaseDateByOneDay(clsDate Date)
	{
		if (Date.Day == 1)
		{
			if (Date.Month == 1)
			{
				Date.Month = 12; Date.Day = 31; Date.Year--;
			}

			else {
				Date.Month--;
				Date.Day = NumberOfDaysInMonth(Date.Month, Date.Year);
			}
		}

		else
		{
			Date.Day--;
		}

		return Date;
	}

	void DecreaseDateByOneDay()
	{
		DecreaseDateByOneDay(*this);
	}

	static clsDate DecreaseDateByOneWeek(clsDate& Date)
	{
		for (int i = 1; i <= 7; i++)
		{
			{
				Date = DecreaseDateByOneDay(Date);
			}
		}

		return Date;
	}

	void DecreaseDateByOneWeek()
	{
		DecreaseDateByOneWeek(*this);
	}

	static clsDate DecreaseDateByXWeeks(short Weeks, clsDate& Date)
	{
		for (short i = 1; i <= Weeks; i++)
		{
			Date = DecreaseDateByOneWeek(Date);
		}

		return Date;
	}

	void DecreaseDateByXWeeks(short Weeks)
	{
		DecreaseDateByXWeeks(Weeks, *this);
	}

	static clsDate DecreaseDateByOneMonth(clsDate& Date)
	{
		if (Date.Month == 1)
		{
			Date.Month = 12;
			Date.Year--;
		}

		else
			Date.Month--;
		//last check day in date should not exceed max days in the current month 
		// example if date is 31/3/2022 decreasing one month should not be 31/2/2022, it should // be 28/2/2022 
		short NumberOfDaysInCurrentMonth = NumberOfDaysInMonth(Date.Month, Date.Year);
		if (Date.Day > NumberOfDaysInCurrentMonth)
		{
			Date.Day = NumberOfDaysInCurrentMonth;
		}
		return Date;
	}

	void DecreaseDateByOneMonth()
	{
		DecreaseDateByOneMonth(*this);
	}

	static clsDate DecreaseDateByXDays(short Days, clsDate& Date) {
		for (short i = 1; i <= Days; i++) {
			Date = DecreaseDateByOneDay(Date);
		}
		return Date;
	}
	void DecreaseDateByXDays(short Days)
	{
		DecreaseDateByXDays(Days, *this);
	}

	static clsDate DecreaseDateByXMonths(short Months, clsDate& Date)
	{
		for (short i = 1; i <= Months; i++)
		{
			Date = DecreaseDateByOneMonth(Date);
		}

		return Date;
	}

	void DecreaseDateByXMonths(short Months)
	{
		DecreaseDateByXMonths(Months, *this);
	}

	static clsDate DecreaseDateByOneYear(clsDate& Date)
	{
		Date.Year--;
		return Date;
	}

	void DecreaseDateByOneYear()
	{
		DecreaseDateByOneYear(*this);
	}

	static clsDate DecreaseDateByXYears(short Years, clsDate& Date)
	{
		Date.Year -= Years;
		return Date;
	}

	void DecreaseDateByXYears(short Years)
	{
		DecreaseDateByXYears(Years, *this);
	}

	static clsDate DecreaseDateByOneDecade(clsDate& Date)
	{
		//Period of 10 years Date.Year -= 10; return Date; 
	}

	void DecreaseDateByOneDecade()
	{
		DecreaseDateByOneDecade(*this);
	}

	static clsDate DecreaseDateByXDecades(short Decades, clsDate& Date)
	{
		Date.Year -= Decades * 10; return Date;
	}

	void DecreaseDateByXDecades(short Decades)
	{
		DecreaseDateByXDecades(Decades, *this);
	}

	static clsDate DecreaseDateByOneCentury(clsDate& Date)
	{
		//Period of 100 years
		// 
		Date.Year -= 100;
		return Date;
	}

	void DecreaseDateByOneCentury()
	{
		DecreaseDateByOneCentury(*this);
	}

	static clsDate DecreaseDateByOneMillennium(clsDate& Date)
	{
		//Period of 1000 years Date.Year -= 1000; return Date; 
	}

	void DecreaseDateByOneMillennium()
	{
		DecreaseDateByOneMillennium(*this);
	}

	static short IsEndOfWeek(clsDate Date)
	{
		return  DayOfWeekOrder(Date.Day, Date.Month, Date.Year) == 6;
	}

	short IsEndOfWeek()
	{
		return IsEndOfWeek(*this);
	}

	static bool IsWeekEnd(clsDate Date)
	{
		//Weekends are Fri and Sat 
		short DayIndex = DayOfWeekOrder(Date.Day, Date.Month, Date.Year);
		return  (DayIndex == 5 || DayIndex == 6);
	}

	bool IsWeekEnd()
	{
		return  IsWeekEnd(*this);
	}

	static bool IsBusinessDay(clsDate Date)
	{
		return !IsWeekEnd(Date);
	}

	bool IsBusinessDay()
	{
		IsBusinessDay(*this);
	}

	static short DayUntilOfEndWeek(clsDate Date)
	{
		return 6 - DayOfWeekOrder(Date.Day, Date.Month, Date.Year);
	}

	short DayUntilOfEndWeek()
	{
		DayUntilOfEndWeek(*this);
	}

	static short DayUntilOfEndMonth(clsDate Date)
	{
		clsDate EndOfMonthDate;

		EndOfMonthDate._Day = NumberOfDaysInMonth(Date._Month, Date._Year);
		EndOfMonthDate._Month = Date._Month;
		EndOfMonthDate._Year = Date._Year;

		return GetDifferenceInDay(Date, EndOfMonthDate, true);
	}

	short DayUntilOfEndMonth()
	{
		DayUntilOfEndMonth(*this);
	}

	static short DayUntilOfEndYear(clsDate Date)
	{
		clsDate EndOfYearDate;

		EndOfYearDate._Day = 31;
		EndOfYearDate._Month = 12;
		EndOfYearDate._Year = Date._Year;

		return GetDifferenceInDay(Date, EndOfYearDate, true);
	}

	short DayUntilOfEndYear()
	{
		DayUntilOfEndYear(*this);
	}

	static short CalculateBusinessDays(clsDate DateFrom, clsDate DateTo)
	{
		short Days = 0;
		while (IsDate1BeforeDate2(DateFrom, DateTo))
		{
			if (IsBusinessDay(DateFrom)) Days++;
			DateFrom = IncreaseDateByOneDay(DateFrom);
		}
		return Days;
	}

	static short CalculateVacationOfDay(clsDate DateFrom, clsDate DateTo)
	{
		/*short DayCount = 0;
		while (IsDate1BeforeDate2(DateFrom, DateTo))
		{
			if (IsBusinessDay(DateFrom))
				DayCount++;

			DateFrom = IncreaseDateByOneDay(DateFrom);

		}
		return DayCount;*/

		return CalculateBusinessDays(DateFrom, DateTo);
	}

	static clsDate CalculateVactionReturnDate(clsDate Date, short VacationDay)
	{
		short WeekEndCounter = 0;

		while (IsWeekEnd(Date))
		{
			Date = IncreaseDateByOneDay(Date);
		}

		for (short i = 1; i <= VacationDay + WeekEndCounter; i++)
		{
			if (IsWeekEnd(Date))
				WeekEndCounter++;
			Date = IncreaseDateByOneDay(Date);
		}

		while (IsWeekEnd(Date))
		{
			Date = IncreaseDateByOneDay(Date);
		}
		return Date;

	}

	static bool IsDate1AfterDate2(clsDate Date1, clsDate Date2)
	{
		return IsDate1AfterDate2(Date1, Date2);
	}

	bool IsDate1AfterDate2(clsDate Date2)
	{
		return IsDate1AfterDate2(*this, Date2);
	}

	enum enDateCompare { Before = 1, Equel = 2, After = 3 };

	static enDateCompare CompareDates(clsDate Date1, clsDate Date2)
	{
		if (IsDate1BeforeDate2(Date1, Date2))
			return enDateCompare::Before;

		if (IsDate1EquelsToDate2(Date1, Date2))
			return enDateCompare::Equel;

		return enDateCompare::After;

	}

	bool IsDate1LessDate2(clsDate Date1, clsDate Date2)
	{
		return ((Date1._Year < Date2._Year) ? true : ((Date1._Year == Date2._Year) ? ((Date1._Month < Date2._Month) ? true : ((Date1._Month == Date2._Month) ? ((Date1._Day < Date2._Day) ? true : false) : false)) : false));
	}

	enDateCompare CompareDates(clsDate Date2)
	{
		return CompareDates(*this, Date2);
	}

};



