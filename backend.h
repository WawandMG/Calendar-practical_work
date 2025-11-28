#pragma once
#include "Note.h"
#include "frontend.h"
#include <SFML/Graphics.hpp>

namespace Backend {
	int64_t String_to_int(std::string s);
	bool Is_Leap(int64_t year);
	bool Day_check(int day, int week_day, int month, int64_t year);
	bool Holiday_check(int day, int month, int64_t year, std::vector<std::pair<Frontend::Date, std::wstring>>& Info);
	bool Holiday_check(int day, int month, int64_t year, std::vector<std::pair<Frontend::Date, Note>>& Info);
	void String_move(std::string& s, bool plus);
	bool Day_check2(int64_t year, int day, int month, int week_day);
	std::pair<int, int> Press_check(int x_, int y_, std::vector<std::vector<std::pair<int, int>>>& Coords);
};

