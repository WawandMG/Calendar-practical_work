#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <string>




namespace Frontend {
	struct Date {
		int day;
		int month;
		int year;
	};
	void Main_Loop();
	void Init(sf::Font & font);
	void Render(sf::RenderWindow& window, std::string year);
	void Months(sf::RenderWindow& window, int64_t year);
	void Days(sf::RenderWindow& window, int start_x, int start_y, int month, int64_t year);
	void Note_window(int x, int y, int64_t year);
	void Render_note(sf::RenderWindow& Window2, Date Datee);
	void New_note(std::wstring Input, Date Datee);
	void Save();
	void Load();
};

