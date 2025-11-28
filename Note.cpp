#include "Note.h"

void Note::Set_string(std::wstring& inp) {
	*s = inp;
	return;
}
std::wstring Note::Get_string() {
	return *s;
	
}
Note::Note() {
	s = new std::wstring;
}