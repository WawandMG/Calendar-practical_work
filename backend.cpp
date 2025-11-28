#include "backend.h"

bool Backend::Is_Leap(int64_t year) {
	return year % 400 == 0 || (year % 100 != 0 && year % 4 == 0);
}

bool Backend::Day_check2(int64_t year, int day, int month, int week_day) {
	std::vector<int> MONTHS = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
	
	if (Is_Leap(year)) {
		MONTHS[1] = 29;
	}
	if (day > MONTHS[month - 1] || week_day > 7)
		return false;
	for (int i = 0; i < month - 1; i++) {
		day += MONTHS[i];
	}
	
	year--;
	day--;
	int64_t res = year * 365 + year / 4 - year / 100 + year / 400 + day;
	res %= 7;
	if (res == week_day)
		return true;
	return false;
}


bool Backend::Day_check(int day, int week_day, int month, int64_t year) {
	int month_days;
	std::vector<int> Month_code = { 1, 4, 4, 0, 2, 5, 0, 3, 6, 1, 4, 6 };

	if ((month < 8 && month % 2 == 1) || month >= 8 && month % 2 == 0) {
		month_days = 31;
	}
	else if (month != 2) {
		month_days = 30;
	}
	else {
		if (Is_Leap(year)) {
			month_days = 29;
			Month_code[0]--;
			Month_code[1]--;
		}
		else {
			month_days = 28;
		}
	}

	if (day <= month_days) {
		
		int formula = (day + Month_code[month - 1] + (6 + year % 100 + (year % 100) / 4) + 5) % 7;
		if (week_day == formula) {
			return true;
		}
		else {
			return false;
		}
	}
	else {
		return false;
	}
}


int64_t Backend::String_to_int(std::string s) {
	int64_t ret = 0;
	for (int i = 0; i < s.size(); i++) {
		ret *= 10;
		ret += s[i] - '0';
	}
	return ret;
}


std::pair<int, int> Backend::Press_check(int x_, int y_, std::vector<std::vector<std::pair<int, int>>>& Coords) {
	for (int i = 0; i < Coords.size(); i++) {
		for (int j = 0; j < Coords[i].size(); j++) {
			int x = Coords[i][j].first;
			int y = Coords[i][j].second;
			if (x_ >= x && y_ >= y && x_ <= x + 25 && y_ <= y + 25) {
				return std::make_pair(i, j);
			}
		}
	}
	return std::make_pair(-1, -1);
}


bool Backend::Holiday_check(int day, int month, int64_t year, std::vector<std::pair<Frontend::Date, std::wstring>>& Info) {
	bool ans = false;
	for (int i = 0; i < Info.size(); i++) {
		if ((Info[i].first.day == -1 || Info[i].first.day == day || day == -1) &&
			(Info[i].first.month == -1 || Info[i].first.month == month || month == -1) &&
			(Info[i].first.year == -1 || Info[i].first.year == year || year == -1)) {
			if ((day == 13) && (month == 9)) {
				if (Is_Leap(year)) {
					ans = false;
					
				}
				else {
					ans = true;
				}
			}
			else if ((day == 12) && (month == 9)) {
				if (Is_Leap(year)) {
					ans = true;
				}
				else {
					ans = false;
				}
			}
			else {
				ans = true;
			}
			
		}
	}
	return ans;
}
bool Backend::Holiday_check(int day, int month, int64_t year, std::vector<std::pair<Frontend::Date, Note>>& note) {
	bool ans = false;
	for (int i = 0; i < note.size(); i++) {
		if ((note[i].first.day == -1 || note[i].first.day == day || day == -1) &&
			(note[i].first.month == -1 || note[i].first.month == month || month == -1) &&
			(note[i].first.year == -1 || note[i].first.year == year || year == -1)) {
			ans = true;
		}
	}
	return ans;
}

void Backend::String_move(std::string& s, bool plus) {
	if (plus) {
		if (s.size() == 0) {
			s.push_back('1');
		}
		else {
			s[s.size() - 1]++;
			for (int i = s.size() - 1; i >= 0; i--) {
				if (s[i] > '9') {
					s[i] = '0';
					if (i == 0) {
						s = "1" + s;

					}
					else {
						s[i - 1]++;
					}
				}
			}
		}
	}
	else if(s.size() > 0) {
		s[s.size() - 1]--;
		for (int i = s.size() - 1; i >= 0; i--) {
			if (s[i] < '0') {
				s[i] += 10;
				if(i != 0){
					s[i - 1]--;
				}
			}
			if (s[i] == '0' && i == 0) {
				s.erase(0, 1);
			}
		}
	}
}