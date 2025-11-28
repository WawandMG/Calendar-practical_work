#pragma once
#include <string>
struct Note {
	std::wstring* s;
	void Set_string(std::wstring &inp);
	std::wstring Get_string();
	Note();
};

