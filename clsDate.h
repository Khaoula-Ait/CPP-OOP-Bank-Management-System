#pragma once
#pragma warning (disable :4996)
#include<iostream>
#include<ctime>
#include<vector>
#include<iomanip>
#include"clsString.h"


using namespace std;

class clsDate
{

private:
	short _Day = 0;
	short _Month = 0;
	short _Year = 0;
	short _Hour = 0;
	short _Minute = 0;
	short _Second = 0;
public:

	clsDate(bool FullDate = false)
	{
		*this=GetSystemDate(FullDate);
	}

	clsDate(string SDate, bool FullDate = false)
	{
		vector<string> vDate = {};
		if (FullDate)
		{
			vector<string>SplitFullDate = clsString::Split(SDate, "-");
			if (SplitFullDate.size() > 0) 
			{
				SDate = SplitFullDate[0];

				vector<string> vTime = clsString::Split(SplitFullDate[1], ":");
				if (vTime.size() > 0)
				{
					_Hour = stoi(vTime[0]);
					_Minute = stoi(vTime[1]);
					_Second = stoi(vTime[2]);
				}
			}

		}
		
		vDate = clsString::Split(SDate, "/");
		if (vDate.size() > 0)
		{
			_Day = stoi(vDate.at(0));
			_Month = stoi(vDate.at(1));
			_Year = stoi(vDate.at(2));
		}
	}

	clsDate(short Day, short Month, short Year)
	{
		_Day = Day;
		_Month = Month;
		_Year = Year;
	}

	clsDate(short Second,short Minute,short Hour,short Day, short Month, short Year)
	{
		_Second = Second;
		_Minute = Minute;
		_Hour = Hour;
		_Day = Day;
		_Month = Month;
		_Year = Year;
	}

	clsDate(short NumberOfDaysFromTheBegginningOfTheYear, short Year)
	{
		*this = GetDateFromDayOrderInYear(NumberOfDaysFromTheBegginningOfTheYear, Year);
	}

	static clsDate GetSystemDate(bool FullDate = false)
	{
		time_t t = time(0);
		tm* now = localtime(&t);
		short Year = 0,Month=0, Day = 0,Hour=0,Minute=0,Second=0;
		
		Day = now->tm_mday;
		Month = now->tm_mon + 1;
		Year = now->tm_year + 1900;
		if(!FullDate)
			return clsDate(Day, Month, Year);
		Hour = now->tm_hour;
		Minute = now->tm_min;
		Second = now->tm_sec;
		return clsDate(Second,Minute,Hour,Day, Month, Year);
	}

	

	short Day()
	{
		return _Day;
	}
	void Day(short Day)
	{
		_Day = Day;
	}

	short Month()
	{
		return _Month;
	}
	void Month(short Month)
	{
		_Month = Month;
	}

	short Year()
	{
		return _Year;
	}
	void Year(short Year)
	{
		_Year = Year;
	}
	


	static bool IsALeapYear(short Year)
	{
		return (Year % 4 == 0) || (Year % 400 == 0 && Year % 100 == 0);
	}
	static bool IsLeapYear(clsDate Date)
	{
		return (Date._Year % 4 == 0) || (Date._Year % 400 == 0 && Date._Year && 100 == 0);
	}
	bool IsaLeapYear()
	{
		return IsALeapYear(this->_Year);
	}

	static bool IsValid(clsDate Date)
	{
		if (Date.Year() < 0)
			return false;
		if (Date.Month() < 0 || Date.Month() > 12)
			return false;

		if (Date.Day() < 0 || Date.Day() > GetTheNumberOfDaysInMonth(Date))
			return false;
		return true;
	}
	bool IsValid()
	{
		return IsValid(*this);
	}

	static short GetTheNumberOfDaysInAYear(short Year)
	{
		return (IsALeapYear(Year) ? 366 : 365);
	}
	static short GetTheNumberOfDaysInAYear(clsDate Date)
	{
		return (IsALeapYear(Date._Year) ? 366 : 365);
	}
	short GetTheNumberOfDaysInAYear()
	{
		return GetTheNumberOfDaysInAYear(this->_Year);
	}

	static short GetTheNumberOfHoursInAYear(short Year)
	{
		return GetTheNumberOfDaysInAYear(Year) * 24;
	}
	static short GetTheNumberOfHoursInAYear(clsDate Date)
	{
		return GetTheNumberOfDaysInAYear(Date._Year) * 24;
	}
	short GetTheNumberOfHoursInAYear()
	{
		return GetTheNumberOfHoursInAYear(this->_Year);
	}

	static short GetTheNumberOfMinutesInAYear(short Year)
	{
		return GetTheNumberOfHoursInAYear(Year) * 60;
	}
	static short GetTheNumberOfMinutesInAYear(clsDate Date)
	{
		return GetTheNumberOfHoursInAYear(Date._Year) * 60;
	}
	short GetTheNumberOfMinutesInAYear()
	{
		return GetTheNumberOfMinutesInAYear(this->_Year);
	}


	static short GetTheNumberOfSecondsInAYear(short Year)
	{
		return GetTheNumberOfMinutesInAYear(Year) * 60;
	}
	static short GetTheNumberOfSecondsInAYear(clsDate Date)
	{
		return GetTheNumberOfMinutesInAYear(Date._Year) * 60;
	}
	short GetTheNumberOfSecondsInAYear()
	{
		return GetTheNumberOfSecondsInAYear(this->_Year);
	}

	static short GetTheNumberOfDaysInMonth(clsDate Date)
	{
		if (Date._Month < 1 || Date._Month>12)
			return 0;
		short NumDays[] = { 31,28,31,30,31,30,31,31,30,31,30,31 };
		return (Date._Month == 2 ? IsALeapYear(Date._Year) ? 29 : 28 : NumDays[Date._Month - 1]);
	}
	static short GetTheNumberOfDaysInMonth(short Month, short Year)
	{
		short NumDays[] = { 31,28,31,30,31,30,31,31,30,31,30,31 };
		return (Month == 2 ? IsALeapYear(Year) ? 29 : 28 : NumDays[Month - 1]);
	}
	short GetTheNumberOfDaysInMonth()
	{
		return GetTheNumberOfDaysInMonth(*this);
	}

	static short GetTheNumberOfHoursInAMonth(short Month, short Year)
	{
		return GetTheNumberOfDaysInMonth(Month, Year) * 24;
	}
	static short GetTheNumberOfHoursInAMonth(clsDate Date)
	{
		return GetTheNumberOfDaysInMonth(Date._Month, Date._Year) * 24;
	}
	short GetTheNumberOfHoursInAMonth()
	{
		return GetTheNumberOfHoursInAMonth(this->_Month, this->_Year);
	}

	static short GetTheNumberOfMinutesInAMonth(clsDate Date)
	{
		return GetTheNumberOfHoursInAMonth(Date._Month, Date._Year) * 60;
	}
	static short GetTheNumberOfMinutesInAMonth(short Month, short Year)
	{
		return GetTheNumberOfHoursInAMonth(Month, Year) * 60;
	}
	short GetTheNumberOfMinutesInAMonth()
	{
		return GetTheNumberOfMinutesInAMonth(this->_Month, this->_Year);
	}

	static short GetTheNumberOfSecondsInAMonth(short Month, short Year)
	{
		return GetTheNumberOfMinutesInAMonth(Month, Year) * 60;
	}
	static short GetTheNumberOfSecondsInAMonth(clsDate Date)
	{
		return GetTheNumberOfMinutesInAMonth(Date._Month, Date._Year) * 60;
	}
	short GetTheNumberOfSecondsInAMonth()
	{
		return GetTheNumberOfSecondsInAMonth(this->_Month, this->_Year);
	}

	static short GetTheNumberOfHoursInADay()
	{
		return 24;
	}

	static short GetTheNumberOfMinutesInADay()
	{
		return GetTheNumberOfHoursInADay() * 60;
	}

	static short GetTheNumberOfSecondsInADay()
	{
		return GetTheNumberOfMinutesInADay() * 60;
	}

	static short GetDayOrderInAWeek(clsDate Date)
	{
		short a = 0, y = 0, m = 0, d = 0;

		a = (14 - Date._Month) / 12;
		y = Date._Year - a;
		m = Date._Month + 12 * a - 2;

		d = (Date._Day + y + (y / 4) - (y / 100) + (y / 400) + (31 * m / 12)) % 7;
		return d;
	}
	short GetDayOrderInAWeek()
	{
		return GetDayOrderInAWeek(*this);
	}

	static string GetDayName(clsDate Date)
	{
		string DaysNames[] = { "Sunday","Monday","Tuesday","Wednesday","Thursday","Friday","Saturday" };

		return DaysNames[GetDayOrderInAWeek(Date)];
	}
	string GetDayName()
	{
		return GetDayName(*this);
	}

	static string GetMonthName(clsDate Date)
	{
		string MonthsNames[] = {"Jan","Feb","Mar","Apr","May","Jun","Jul","Aug","Sep","Oct","Nov","Dec"};
		return MonthsNames[Date._Month - 1];
	}

	static void PrintMonthCalendar(clsDate Date)
	{
		short TotalDays = GetTheNumberOfDaysInMonth(Date._Month, Date._Year);
		short FirstDayOrderInWeek = GetDayOrderInAWeek(Date);
		string MonthName = GetMonthName(Date);
		printf("\n  ________________%s_______________\n", MonthName.c_str());
		printf("\n  Sun  Mon  Tue  Wed  Thu  Fri  Sat  \n");
		short i = 0;
		for (i = 0; i < FirstDayOrderInWeek; i++)
		{
			cout << "     ";
		}

		for (short j = 1; j < TotalDays; j++)
		{
			printf("%5d", j);

			if (++i == 7)
			{
				printf("\n");
				i = 0;
			}
		}
		printf("\n  _________________________________\n");


	}
	void PrintMonthCalendar()
	{
		PrintMonthCalendar(*this);
	}

	static void PrintYearCalander(clsDate Date)
	{
		printf("\n  __________________________________\n");
		printf("\n           Year - %d\n", Date._Year);
		printf("\n  __________________________________\n");

		for (short i = 1; i <= 12; i++)
		{
			Date._Month = i;
			PrintMonthCalendar(Date);
			printf("\n\n");
		}

	}
	void PrintYearCalander()
	{
		PrintYearCalander(*this);
	}

	static short GetTheNumberOfDaysFromTheBeginningOfTheYear(clsDate Date)
	{
		short TotalDays = 0;
		short Month = Date._Month;
		for (short i = 1; i < Month; i++)
		{
			Date._Month = i;
			TotalDays += GetTheNumberOfDaysInMonth(Date);
		}
		TotalDays += Date._Day;

		return TotalDays;
	}
	short GetTheNumberOfDaysFromTheBeginningOfTheYear()
	{
		return GetTheNumberOfDaysFromTheBeginningOfTheYear(*this);
	}


	static clsDate GetDateFromDayOrderInYear(short DayOrderInyear, short Year)
	{
		clsDate Date;
		Date._Year = Year;
		Date._Month = 1;

		short Remainingdays = DayOrderInyear;
		short DaysInMonth = 0;
		while (true)
		{
			DaysInMonth = GetTheNumberOfDaysInMonth(Date);
			if (Remainingdays > DaysInMonth)
			{
				Date._Month++;
				Remainingdays -= DaysInMonth;
			}
			else
			{
				Date._Day = Remainingdays;
				break;
			}
		}

		return Date;
	}
	clsDate GetDateFromDayOrderInYear()
	{
		return  GetDateFromDayOrderInYear(this->_Day, this->_Year);
	}

	static bool IsLastDayInMonth(clsDate Date)
	{
		return (Date._Day == GetTheNumberOfDaysInMonth(Date));
	}
	bool IsLastDayInMonth()
	{
		return IsLastDayInMonth(*this);
	}

	static bool IsLastMonthInYear(clsDate Date)
	{
		return(Date._Month == 12);
	}
	bool IsLastMonthInYear()
	{
		return IsLastMonthInYear(*this);
	}

	static clsDate AddDaysToDate(clsDate& Date, short NumbersOfDaysToAdd)
	{
		short TotalDaysToAdd = NumbersOfDaysToAdd + Date._Day;
		short NumberOfDaysInMonth = 0;
		Date._Day = 1;
		while (true)
		{
			NumberOfDaysInMonth = GetTheNumberOfDaysInMonth(Date);
			if (TotalDaysToAdd > NumberOfDaysInMonth)
			{
				if (IsLastMonthInYear(Date))
				{
					Date._Month = 1;
					Date._Year++;
				}
				else
				{
					Date._Month++;
				}
				TotalDaysToAdd -= NumberOfDaysInMonth;
			}
			else
			{
				Date._Day = TotalDaysToAdd;
				return Date;
			}
		}
	}
	clsDate AddDaysToDate(short NumberOfDaysToAdd)
	{
		return AddDaysToDate(*this, NumberOfDaysToAdd);
	}

	static clsDate AddDaysToDate2(clsDate& Date, short NumbersOfDaysToAdd)
	{
		short TotalDaysToAdd = NumbersOfDaysToAdd + GetTheNumberOfDaysFromTheBeginningOfTheYear(Date);
		short NumberOfDaysInYear = 0;
		short NumberOfDaysInMonth = 0;
		short RemainingDays = TotalDaysToAdd;
		Date._Month = 1;

		while (true)
		{
			NumberOfDaysInYear = GetTheNumberOfDaysInAYear(Date._Year);
			NumberOfDaysInMonth = GetTheNumberOfDaysInMonth(Date);
			if (RemainingDays > NumberOfDaysInYear)
			{
				RemainingDays -= NumberOfDaysInYear;
				Date._Year++;
			}
			else
			{
				if (RemainingDays > NumberOfDaysInMonth)
				{
					Date._Month++;
					RemainingDays -= NumberOfDaysInMonth;
					if (IsLastMonthInYear(Date))
					{
						Date._Month = 1;
						Date._Year++;
					}
				}
				else
				{
					Date._Day = RemainingDays;
					return Date;
				}
			}
		}
	}
	clsDate AddDaysToDate2(short NumberOfDaysToAdd)
	{
		AddDaysToDate2(*this, NumberOfDaysToAdd);;
	}

	static bool IsDate1BeforeDate2(clsDate Date1, clsDate Date2)
	{
		return(Date1._Year < Date2._Year ? true : (Date1._Year == Date2._Year ? (Date1._Month < Date2._Month ? true : (Date1._Month == Date2._Month ? (Date1._Day < Date2._Day) : false)) : false));
	}
	bool IsDate1BeforeDate2(clsDate Date2)
	{
		return IsDate1BeforeDate2(*this, Date2);
	}

	static bool IsDate1EqualsToDate2(clsDate Date1, clsDate Date2)
	{
		return (Date1._Day == Date2._Day ? (Date1._Month == Date2._Month ? (Date1._Year == Date2._Year) : false) : false);
	}
	bool IsDate1EqualsToDate2(clsDate Date2)
	{
		return IsDate1EqualsToDate2(*this, Date2);
	}

	static clsDate IncreaseDateByOnDay(clsDate &Date)
	{
		if (IsLastDayInMonth(Date))
		{
			Date._Day = 1;
			if (IsLastMonthInYear(Date))
			{
				Date._Month = 1;
				Date._Year++;
			}
			else
			{
				Date._Month++;
			}
		}
		else
		{
			Date._Day++;
		}
		return Date;
	}
	clsDate IncreaseDateByOnDay()
	{
		return IncreaseDateByOnDay(*this);
	}

	static void SwapDates(clsDate& Date1, clsDate& Date2)
	{
		clsDate TempDate;
		TempDate = Date1;
		Date1 = Date2;
		Date2 = TempDate;
	}

	static short GetDiffrenceInDays(clsDate Date1, clsDate Date2, short IncludeLastDay = true)
	{

		if (IsDate1EqualsToDate2(Date1, Date2))
		{
			return (IncludeLastDay ? 1 : 0);
		}

		short DiffrenceCounter = 0;
		short ReverseFlag = 1;

		if (!IsDate1BeforeDate2(Date1, Date2))
		{
			SwapDates(Date1, Date2);
			ReverseFlag = -1;
		}


		while (IsDate1BeforeDate2(Date1, Date2))
		{
			DiffrenceCounter++;
			Date1 = IncreaseDateByOnDay(Date1);
		}

		return ((IncludeLastDay ? ++DiffrenceCounter : DiffrenceCounter) * ReverseFlag);

	}
	short GetDiffrenceInDays(clsDate Date2, short IncludeLastDay = true)
	{
		return GetDiffrenceInDays(*this, Date2, IncludeLastDay);
	}

	//   AGE

	static short GetMyAgeInDays(clsDate BirthDay)
	{
		clsDate ToDay;
		return GetDiffrenceInDays(BirthDay, ToDay);
	}
	short GetMyAgeInDays()
	{
		return  GetMyAgeInDays(*this);
	}



	//      I N C R E A S E      D A T E

	static clsDate IncreaseDateByXDays(clsDate& Date, short xDays)
	{
		for (short i = 0; i < xDays; i++)
		{
			Date = IncreaseDateByOnDay(Date);
		}
		return Date;
	}
	clsDate IncreaseDateByXDays(short XDays)
	{
		return IncreaseDateByXDays(*this, XDays);
	}

	static clsDate IncreaseDateByOneWeek(clsDate& Date)
	{
		return IncreaseDateByXDays(Date, 7);
	}
	clsDate IncreaseDateOneByWeek()
	{
		return IncreaseDateByOneWeek(*this);
	}

	static clsDate IncreaseDateByXWeeks(clsDate& Date, short XWeeks)
	{
		for (short i = 0; i < XWeeks; i++)
		{
			Date = IncreaseDateByOneWeek(Date);
		}
		return Date;
	}
	clsDate IncreaseDateByXWeeks(short XWeeks)
	{
		return  IncreaseDateByXWeeks(*this, XWeeks);
	}

	static clsDate IncreaseDateByOneMonth(clsDate& Date)
	{
		IsLastMonthInYear(Date) ? Date._Month = 1 : Date._Month++;
		short NumberOfDaysInCurrentMonth = 0;
		NumberOfDaysInCurrentMonth = GetTheNumberOfDaysInMonth(Date);
		if (Date._Day > NumberOfDaysInCurrentMonth)
			Date._Day = NumberOfDaysInCurrentMonth;
		return Date;
	}
	clsDate IncreaseDateByOneMonth()
	{
		return IncreaseDateByOneMonth(*this);
	}

	static clsDate IncreaseDateByXMonths(clsDate& Date, short XMonths)
	{
		for (short i = 0; i < XMonths; i++)
		{
			Date = IncreaseDateByOneMonth(Date);
		}
		return Date;
	}
	clsDate IncreaseDateByXMonths(short XMonths)
	{
		return IncreaseDateByXMonths(*this, XMonths);
	}

	static clsDate IncreaseDateByOneYear(clsDate& Date)
	{
		Date._Year++;
		return Date;
	}
	clsDate IncreaseDateByOneYear()
	{
		return IncreaseDateByOneYear(*this);
	}

	static clsDate IncreaseDateByXYears(clsDate& Date, short XYears)
	{
		Date._Year += XYears;
		return Date;
	}
	clsDate IncreaseDateByXYears(short XYears)
	{
		return IncreaseDateByXYears(*this, XYears);
	}

	static clsDate IncreaseDateByOneDecade(clsDate& Date)
	{
		Date._Year += 10;
		return Date;
	}
	clsDate IncreaseDateByOneDecade()
	{
		return IncreaseDateByOneDecade(*this);
	}

	static clsDate IncreaseDateByXDecades(clsDate& Date, short XDecades)
	{
		Date._Year += (XDecades * 10);
		return Date;
	}
	clsDate IncreaseDateByXDecades(short XDecades)
	{
		return IncreaseDateByXDecades(*this, XDecades);
	}

	static clsDate IncreaseDateByOneCentry(clsDate& Date)
	{
		Date._Year += 100;
		return Date;
	}
	clsDate IncreaseDateByOneCentry()
	{
		return IncreaseDateByOneCentry(*this);
	}

	static clsDate IncreaseDateByXCentries(clsDate& Date, short XCentries)
	{
		Date._Year += (XCentries * 100);
		return Date;
	}
	clsDate IncreaseDateByXCentries(short XCentries)
	{
		return IncreaseDateByXCentries(*this, XCentries);
	}

	static clsDate IncreaseDateByMillennuim(clsDate& Date)
	{
		Date._Year += 1000;
		return Date;
	}
	clsDate IncreaseDateByMillennuim()
	{
		return IncreaseDateByMillennuim(*this);
	}

	//     D E C R E A S E    D A T E

	static bool IsFirstDayInMonth(clsDate Date)
	{
		return (Date._Day == 1);
	}
	bool IsFirstDayInMonth()
	{
		return IsFirstDayInMonth(*this);
	}

	static bool IsFirstMonthInYear(clsDate Date)
	{
		return (Date._Month == 1);
	}


	static clsDate DecreaseDateByOneDay(clsDate& Date)
	{
		if (IsFirstDayInMonth(Date))
		{
			if (IsFirstMonthInYear(Date))
			{
				Date._Month = 1;
				Date._Year--;
			}
			else
			{
				Date._Month--;
			}
			Date._Day = GetTheNumberOfDaysInMonth(Date);
		}
		else
		{
			Date._Day--;
		}
		return Date;
	}
	clsDate DecreaseDateByOneDay()
	{
		return DecreaseDateByOneDay(*this);
	}

	static clsDate DecreaseDateByXDays(clsDate& Date, short XDays)
	{
		for (short i = 0; i < XDays; i++)
		{
			Date = DecreaseDateByOneDay(Date);
		}
		return Date;
	}
	clsDate DecreaseDateByXDays(short XDays)
	{
		return DecreaseDateByXDays(*this, XDays);
	}

	static clsDate DecreaseDateByOneWeek(clsDate& Date)
	{
		for (short i = 0; i < 7; i++)
			Date = DecreaseDateByOneDay(Date);
		return Date;
	}
	clsDate DecreaseDateByOneWeek()
	{
		return DecreaseDateByOneWeek(*this);
	}

	static clsDate DecreaseDateByXWeeks(clsDate& Date, short XWeeks)
	{
		for (short i = 0; i < XWeeks; i++)
		{
			Date = DecreaseDateByOneWeek(Date);
		}
		return Date;
	}
	clsDate DecreaseDateByXWeeks(short XWeeks)
	{
		return DecreaseDateByXWeeks(*this, XWeeks);
	}

	static clsDate DecreaseDateByOneMonth(clsDate& Date)
	{
		IsFirstMonthInYear(Date) ? Date._Month = 1 : Date._Month--;
		return Date;
	}
	clsDate DecreaseDateByOneMonth()
	{
		return DecreaseDateByOneMonth(*this);
	}

	static clsDate DecreaseDateByXMonths(clsDate& Date, short XMonths)
	{
		for (short i = 0; i < XMonths; i++)
		{
			Date = DecreaseDateByOneMonth(Date);
		}
		return Date;
	}
	clsDate DecreaseDateByXMonths(short XMonths)
	{
		return DecreaseDateByXMonths(*this, XMonths);
	}

	static clsDate DecreaseDateByOneYear(clsDate& Date)
	{
		Date._Year--;
		return Date;
	}
	clsDate DecreaseDateByOneYear()
	{
		return DecreaseDateByOneYear(*this);
	}

	static clsDate DecreaseDateByXYears(clsDate& Date, short XYears)
	{
		Date._Year -= XYears;
		return Date;
	}
	clsDate DecreaseDateByXYears(short XYears)
	{
		return DecreaseDateByXYears(*this,XYears);
	}

	static clsDate DecreaseDateByOneDecade(clsDate& Date)
	{
		Date._Year -= 10;
		return Date;
	}
	clsDate DecreaseDateByOneDecade()
	{
		return DecreaseDateByOneDecade(*this);
	}

	static clsDate DecreaseDateByXDecades(clsDate& Date, short XDecades)
	{
		Date._Year -= (XDecades * 10);
		return Date;
	}
	clsDate DecreaseDateByXDecades(short XDecades)
	{
		return DecreaseDateByXDecades(*this, XDecades);
	}

	static clsDate DecreaseDateByOneCentry(clsDate& Date)
	{
		Date._Year -= 100;
		return Date;
	}
	clsDate DecreaseDateByOneCentry()
	{
		return DecreaseDateByOneCentry(*this);
	}

	static clsDate DecreaseDateByXCentries(clsDate& Date, short XCentries)
	{
		Date._Year -= (XCentries * 100);
		return Date;
	}
	clsDate DecreaseDateByXCentries(short XCentries)
	{
		return DecreaseDateByXCentries(*this, XCentries);
	}

	static clsDate DecreaseDateByOneMillennium(clsDate& Date)
	{
		Date._Year -= 1000;
		return Date;
	}
	clsDate DecreaseDateByOneMillennium()
	{
		return  DecreaseDateByOneMillennium(*this);
	}

	static bool IsEndOfWeek(clsDate Date)
	{
		return (GetDayOrderInAWeek(Date) == 6);
	}
	bool IsEndOfWeek()
	{
		return IsEndOfWeek(*this);
	}

	static bool IsWeekEnd(clsDate Date)
	{
		short DayOrder = GetDayOrderInAWeek(Date);
		return (DayOrder == 6 || DayOrder == 5);
	}
	bool IsWeekEnd()
	{
		return IsWeekEnd(*this);
	}

	static bool IsBusinessDay(clsDate Date)
	{
		return !(IsWeekEnd(Date));
	}
	bool IsBusinessDay()
	{
		return IsBusinessDay(*this);
	}

	static short DaysUntilEndOfWeek(clsDate Date)
	{
		return (6 - GetDayOrderInAWeek(Date));
	}
	short DaysUntilEndOfWeek()
	{
		return DaysUntilEndOfWeek(*this);
	}

	static short DaysUntilEndOfMonths(clsDate Date)
	{
		return (GetTheNumberOfDaysInMonth(Date) - Date._Day);
	}
	short DaysUntilEndOfMonths()
	{
		return DaysUntilEndOfMonths(*this);
	}

	static short DaysUntilEndOfYear(clsDate Date)
	{
		return (GetTheNumberOfDaysInAYear(Date._Year) - GetTheNumberOfDaysFromTheBeginningOfTheYear(Date));
	}
	short DaysUntilEndOfYear()
	{
		return DaysUntilEndOfYear(*this);
	}

	static short CalculateVacationDays(clsDate _DateFrom, clsDate _DateTo,bool IncludeLastDay=true)
	{
		if (IsDate1EqualsToDate2(_DateFrom, _DateTo))
			return 0;

	short SwapDateFalg = 1;

		if (!IsDate1BeforeDate2(_DateFrom, _DateTo))
		{
			SwapDates(_DateFrom, _DateTo);
			SwapDateFalg = -1;
		}

		short TotalVacationDays = 0;

		if (IsDate1BeforeDate2(_DateFrom, _DateTo))
		{
			if (!IsWeekEnd(_DateFrom))
			{
				TotalVacationDays++;
			}
			_DateFrom = IncreaseDateByOnDay(_DateFrom);
		}
		return ((IncludeLastDay ? TotalVacationDays++ : TotalVacationDays) * SwapDateFalg);
	}
	short CalculateVacationDays(clsDate _DateTo,short IncludeLastDay=true)
	{
		return CalculateVacationDays(*this, _DateTo, IncludeLastDay);
	}

	static clsDate CalculateVacationReturnDate(clsDate _DateFrom, short VacationDays)
	{
		if (VacationDays == 0)
		{
			return _DateFrom;
		}

		clsDate ReturnDate=_DateFrom;
		short NumberOfWeekEndDays = 0;
		for (short i = 0; i < VacationDays + NumberOfWeekEndDays; i++)
		{
			if (IsWeekEnd(ReturnDate))
				NumberOfWeekEndDays++;

			ReturnDate = IncreaseDateByOnDay(ReturnDate);

		}
		while (IsWeekEnd(ReturnDate))
			ReturnDate = IncreaseDateByOnDay(ReturnDate);
		return ReturnDate;
	}
	clsDate CalculateVacationReturnDate(short VacationDays)
	{
		return CalculateVacationReturnDate(*this, VacationDays);
	}

	static bool IsDate1AfterDate2(clsDate Date1, clsDate Date2)
	{
		return (Date1._Year > Date2._Year ? true : (Date1._Year == Date2._Year ? (Date1._Month > Date2._Month ? true : (Date1._Month == Date2._Month ? (Date1._Day > Date2._Day) : false)) : false));
	}
	bool IsDate1AfterDate2(clsDate Date2)
	{
		return IsDate1AfterDate2(*this, Date2);
	}
	
	enum enDateStatus{eBefore=-1,eEqual=0,eAfter=1};

	static enDateStatus CompareDate(clsDate Date1, clsDate Date2)
	{
		if (IsDate1BeforeDate2(Date1, Date2))
			return enDateStatus::eBefore;
		if (IsDate1EqualsToDate2(Date1, Date2))
			return enDateStatus::eEqual;
		if (IsDate1AfterDate2(Date1, Date2))
			return enDateStatus::eAfter;

	}
	enDateStatus CompareDate(clsDate Date2)
	{
		return  CompareDate(Date2);
	}

	static string GetStringDate(clsDate Date)
	{
		string SDate = to_string(Date._Day) + "/" + to_string(Date._Month) + "/" + to_string(Date._Year);

		return SDate;
	}
	string GetStringDate()
	{
		return GetStringDate(*this);
	}
	static string GetFullStringDate(clsDate Date)
	{
		string SDate = to_string(Date._Day) + "/" + to_string(Date._Month) + "/" + to_string(Date._Year)+"-"+to_string(Date._Hour)+":"+to_string(Date._Minute)+":"+to_string(Date._Second);
		return SDate;
	}
	string GetFullStringDate()
	{
		return   GetFullStringDate(*this);
	}
	static void Print(clsDate Date)
	{
		cout << GetStringDate(Date);
	}
	void Print()
	{
		Print(*this);
	}
};

