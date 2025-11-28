#include "frontend.h"
#include "backend.h"
#include "Note.h"
#include <string>
#include <fstream>

/*
struct Date {
    int day;
    int month;
    int year;
};
*/

static bool RUS = false;

static std::vector<std::vector<std::pair<int, int>>> Coords(13, std::vector<std::pair<int, int>>(32 , std::make_pair(0, 0)));
std::vector<std::pair<Frontend::Date, std::wstring>> Info = { 
    {{1, 1, -1}, L"Noviy God"},
    {{8, 4, -1}, L"Den rojdenya moi"},
    {{27, 10, 2024}, L":3"},
    {{28, -1, -1}, L"DVADCAT VOSEM UDAROV NOJOM"},
    {{9, 3, -1}, L"Den Nestandartno mislashih ludey"},
    {{10, 3, -1}, L"Den Standartno mislashih ludey"},
    {{1, 6, -1}, L"Pride LG TV+"},
    {{-1, 12, -1}, L"Pride month kashi iz opilok"},
    {{13, 9, -1}, L"Den Programista"},
    {{12, 9, -1}, L"Den Programista"}
};

std::vector<std::pair<Frontend::Date, std::wstring>> Info_RUS = {
    {{1, 1, -1}, L"Новый год"},
    {{8, 4, -1}, L"Мой день рождения"},
    {{27, 10, 2024}, L":3"},
    {{28, -1, -1}, L"ДВАДЦАТЬ ВОСЕМЬ УДАРОВ НОЖОМ!!"},
    {{9, 3, -1}, L"День нестандартно мыслящих людей"},
    {{10, 3, -1}, L"День стандартно мыслящих людей"},
    {{1, 6, -1}, L"LG TV+ Гордость"},
    {{-1, 12, -1}, L"Месяц гордости каши из опилок"},
    {{13, 9, -1}, L"День программиста"},
    {{12, 9, -1}, L"День программиста"}

};

std::vector <std::pair<Frontend::Date, Note>> Dynamic_notes;
int ind = 0;
void Frontend::Main_Loop() {
    const int Width = 1500;
    const int Height = 1000;

    const int Month_size = 10;
    const int Week_size = 10;
    sf::RenderWindow window(sf::VideoMode(Width, Height), L"Календарь", sf::Style::Default);
    window.setVerticalSyncEnabled(true); 
    window.setKeyRepeatEnabled(false);
    std::vector<sf::Event> Code;
    std::vector<int> Konami_code = { sf::Keyboard::Up, sf::Keyboard::Up, sf::Keyboard::Down, sf::Keyboard::Down,
        sf::Keyboard::Left, sf::Keyboard::Right, sf::Keyboard::Left, sf::Keyboard::Right, sf::Keyboard::B, sf::Keyboard::A };
    // SECRET CODE FOR RUSSIAN: UP UP DOWN DOWN LEFT RIGHT LEFT RIGHT B A
    std::string Year = "2025";
    
    while (window.isOpen()) {

        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::KeyPressed) {
                Code.push_back(event);
            }
            if (event.type == sf::Event::Closed) {
                window.close();
            }

            bool Is_konami_code = false;
            for (int i = 0; i < Code.size() && !Is_konami_code; i++) {
                int num = 0;
                for (int j = i; j < i + 10 && j < Code.size(); j++) {
                    if (Code[j].key.code == Konami_code[j - i]) {
                        num++;
                    }
                    else {
                        break;
                    }
                }
                if (num == 10) {
                    Is_konami_code = true;
                }
            }
            if (Is_konami_code) {
                RUS = !RUS;
                Code.clear();
            }
            if (Code.size() >= 100) {
                Code.clear();
            }

            if (event.key.code == sf::Keyboard::Backspace && event.type == sf::Event::KeyPressed) {
                if (Year.size() > 0) {
                    Year.pop_back();
                }
            }
            if (event.key.code == sf::Keyboard::Delete && event.type == sf::Event::KeyPressed) {
                if (Year.size() > 0) {
                    Year.erase(0, 1);
                }
            }

            if (event.key.code == sf::Keyboard::Left && event.type == sf::Event::KeyPressed) {
                Backend::String_move(Year, false);
            }
            if (event.key.code == sf::Keyboard::Right && event.type == sf::Event::KeyPressed) {
                Backend::String_move(Year, true);
            }
            if (event.type == sf::Event::TextEntered) {

                if (event.text.unicode >= '0' && event.text.unicode <= '9') {
                    Year += event.text.unicode;
                }
            }
            
            if (event.type == sf::Event::MouseButtonPressed) {
                int x_ = event.mouseButton.x;
                int y_ = event.mouseButton.y;
                Note_window(x_, y_, Backend::String_to_int(Year));

            }

            if (event.key.code == sf::Keyboard::F1 && event.type == sf::Event::KeyPressed) {
                Save();
            }
            if (event.key.code == sf::Keyboard::F2 && event.type == sf::Event::KeyPressed) {
                Load();
            }
            

        }
        Frontend::Render(window, Year.size() == 0 ? "" : Year);
    }
}


// Инициализация шгрифьа(шрифта)
void Frontend::Init(sf::Font& font) {
    if (!font.loadFromFile("Arial/arialmt.ttf")) {
        exit(0);
    }
}


// Эта штука все рисует
void Frontend::Render(sf::RenderWindow& window, std::string Year) {
    window.clear({242, 242, 203});
    
    if (Year == "1987") {
        sf::Texture textura;
        textura.loadFromFile("MSHKFREDE.png");
        // 200 500
        sf::Sprite Fnaf;
        Fnaf.setTexture(textura);
        Fnaf.setPosition(0, 0);
        window.draw(Fnaf);
    }
    else if (Year == "1984") {
        sf::Texture textura;
        textura.loadFromFile("1984.png");
        // 200 500
        sf::Sprite spr;
        spr.setTexture(textura);
        spr.setPosition(0, 0);
        window.draw(spr);
    } else if (Year == "3") {
        sf::Texture textura;
        textura.loadFromFile("Phantom.png");
        // 200 500
        sf::Sprite MGS;
        MGS.setTexture(textura);
        MGS.setPosition(0, 0);
        window.draw(MGS);
        
    }

    sf::RectangleShape rect;
    rect.setSize(sf::Vector2f(800, 60));
    rect.setPosition(0, 0);
    rect.setFillColor({ 130, 130, 130 });
    window.draw(rect);

    sf::Font font;
    Init(font);
    sf::Text Player_text(Year, font, 50);
    Player_text.setFillColor({ 220, 220, 219 });
    window.draw(Player_text);

    std::int64_t intYear = Backend::String_to_int(Year);
    Months(window, intYear);
    
    std::wstring string_code;
    string_code = L"UP UP DOWN DOWN LEFT RIGHT LEFT RIGHT B A";
    sf::Text Code_hint(string_code, font, 15);
    Code_hint.setFillColor({ 0, 0, 0 });
    Code_hint.setPosition({ 1150, 10 });
    window.draw(Code_hint);

    window.display();
}




void Frontend::Months(sf::RenderWindow& window, int64_t year) {
    /*
        Ширина - 880
        Отступ от краев 10 по бокам
        Отступо сврху - 99
        под каждый месяц по 215 в ширину
        Под каждый месяц по 400 в высоту
    */
    ind = 0;

    std::vector<std::wstring> Month = { L"Yanvar", L"Fevral", L"Mart", L"Apryel", L"Mayy", L"Iyn",
    L"Iyl", L"Avgust", L"Sentyabr", L"Oktyabr", L"Noyabr", L"Decabr" };

    std::vector<std::wstring> Month_RUS = { L"Январь", L"Февраль", L"Март", L"Апрель", L"Май", L"Июнь",
    L"Июль", L"Август", L"Сентябрь", L"Октябрь", L"Ноябрь", L"Декабрь" };

    const int start_x = 10;
    const int start_y = 140;

    const int Rect_width = 205;
    const int Rect_height = 60;

    const int width = 380;
    const int hieght = 290;

    sf::Font font;
    Frontend::Init(font);
    sf::Text txt("", font, 40);
    txt.setFillColor(sf::Color::White);

    sf::RectangleShape rect;
    rect.setSize(sf::Vector2f({ Rect_width, Rect_height }));
    rect.setFillColor({ 201, 201, 201 });
    for (int i = 0, h = 0; i < 3; i++) {
        for (int j = 0; j < 4; j++) {
            txt.setString(!RUS ? Month[h] : Month_RUS[h]);
            rect.setPosition(sf::Vector2f({ start_x + float(width * j), start_y + float(hieght * i)}));
            window.draw(rect);
            txt.setPosition(sf::Vector2f({ start_x + float(width * j), start_y + float(hieght * i) }));
            window.draw(txt);
            if(year > 0)
                Frontend::Days(window, start_x + width * j, start_y + hieght * i + Rect_height, h + 1, year);
            h++;
        }
    }
}

void Frontend::Days(sf::RenderWindow& window, int start_x, int start_y, int month, int64_t year) {
    std::vector<std::wstring> Week_day = { L"Pn", L"Vt", L"Sr", L"Cht", L"Pt", L"Sb",
    L"Vs"};
    
    std::vector<std::wstring> Week_day_RUS = { L"Пн", L"Вт", L"Ср", L"Чт", L"Пт", L"Сб",
    L"Вс" };

    sf::Font font;
    Init(font);
    sf::Text txt("", font, 17);
    txt.setFillColor(sf::Color::Black);

    const int Day_size = 25;
    sf::RectangleShape rect;
    rect.setSize(sf::Vector2f(Day_size, Day_size));
    start_y += 10;
    rect.setFillColor(sf::Color::White);
    int day = 1;
    for (int i = 0; i < 7; i++) {        
        for (int j = 0; j < 7; j++) {
            if (i == 0) {
                rect.setFillColor({242, 242, 94});
            } else if (Backend::Holiday_check(day, month, year, Dynamic_notes)) {
               rect.setFillColor({238, 228, 164});
            } else if (j >= 5 && i != 0) {
                rect.setFillColor({ 255, 50, 50 });
            } else {
                rect.setFillColor({200, 200, 200});
            }
            rect.setPosition(sf::Vector2f(float(start_x + (Day_size + 5) * i), float(start_y + (Day_size + 5) * j)));
            window.draw(rect);

           

            txt.setString(!RUS? Week_day[j]: Week_day_RUS[j]);

            if (i == 0) {
                txt.setPosition(sf::Vector2f(float(start_x + (Day_size + 5) * i), float(start_y + (Day_size + 5) * j)));
                window.draw(txt);
            }
            else {
                if (Backend::Day_check2(year, day, month, j)) {
                   Coords[month][day] = {start_x + (Day_size + 5) * i, start_y + (Day_size + 5) * j};

                    txt.setString(std::to_string(day));
                    txt.setPosition(sf::Vector2f(float(start_x + (Day_size + 5) * i), float(start_y + (Day_size + 5) * j)));
                    txt.setFillColor({ 30, 30, 30 });
                    if (Backend::Holiday_check(day, month, year, Info)) {
                        txt.setFillColor({ 51, 51, 255 });
                    }
                    window.draw(txt);
                    day++;
                    
                }
            }
            
        }
    }
}


void Frontend::Note_window(int x, int y, int64_t Year) {
    std::pair<int, int> temp;
    temp = Backend::Press_check(x, y, Coords);
    if (temp == std::make_pair(-1, -1)) {
        return;
    }
    Date Datee = { temp.second, temp.first, Year };
    const int Width = 1000;
    const int Height = 600;
    sf::RenderWindow Window2(sf::VideoMode(Width, Height), L"Zametki", sf::Style::Default);
    Render_note(Window2, Datee);   
    
}

void Frontend::Render_note(sf::RenderWindow& Window2, Frontend::Date Datee) {
    sf::Texture textura;
    sf::Sprite Sherlock;
    Sherlock.setPosition({ 0, 0 });
    sf::Sprite LGTV;
    LGTV.setPosition({ 0, 0 });
    sf::Sprite Kasha;
    Kasha.setPosition({ 0, 0 });

    std::vector<std::pair<int, bool>> Notes;
    Window2.setVerticalSyncEnabled(true);
    Window2.setKeyRepeatEnabled(false);
    for (int i = 0; i < Info.size(); i++) {
        if ((Info[i].first.day == -1 || Info[i].first.day == Datee.day || Datee.day == -1) &&
            (Info[i].first.month == -1 || Info[i].first.month == Datee.month || Datee.month == -1) &&
            (Info[i].first.year == -1 || Info[i].first.year == Datee.year || Datee.year == -1)) {
            Notes.push_back(std::make_pair(i, false));
        }
    }
    for (int i = 0; i < Dynamic_notes.size(); i++) {
        if ((Dynamic_notes[i].first.day == -1 || Dynamic_notes[i].first.day == Datee.day || Datee.day == -1) &&
            (Dynamic_notes[i].first.month == -1 || Dynamic_notes[i].first.month == Datee.month || Datee.month == -1) &&
            (Dynamic_notes[i].first.year == -1 || Dynamic_notes[i].first.year == Datee.year || Datee.year == -1)) {
            Notes.push_back(std::make_pair(i, true));
        }
    }
    sf::RectangleShape rect;
    rect.setFillColor({ 200, 200, 173 });
    rect.setSize(sf::Vector2f(945, 45));
    sf::Font font;
    Frontend::Init(font);
    sf::Text txt("", font, 30);
    sf::Text Inp("", font, 30);
    txt.setFillColor({ 245, 245, 240, 200 });
    sf::Event event;

    int mxi = Notes.size();
    std::wstring Input;
    while (Window2.isOpen()){
        Window2.clear({ 250, 250, 199 });
        
        Date Poshalko = {9, 3, -1};
        Date Poshalko2 = { 1, 6, -1 };
        Date Poshalko3 = { -1, 12, -1 };
        Date Poshalko4 = { 10, 3, -1 };
        /*
        if ((Poshalko.day == -1 || Poshalko.day == Datee.day || Datee.day == -1) &&
            (Poshalko.month == -1 || Poshalko.month == Datee.month || Datee.month == -1) &&
            (Poshalko.year == -1 || Poshalko.year == Datee.year || Datee.year == -1)) {
            textura.loadFromFile("SHERLOCKPOSHALKA.png");
            Sherlock.setTexture(textura);
            Window2.draw(Sherlock);
        }
        */
        if ((Poshalko2.day == -1 || Poshalko2.day == Datee.day || Datee.day == -1) &&
            (Poshalko2.month == -1 || Poshalko2.month == Datee.month || Datee.month == -1) &&
            (Poshalko2.year == -1 || Poshalko2.year == Datee.year || Datee.year == -1)) {
            textura.loadFromFile("LG_TV.png");
            LGTV.setTexture(textura);
            Window2.draw(LGTV);
        }
        if ((Poshalko3.day == -1 || Poshalko3.day == Datee.day || Datee.day == -1) &&
            (Poshalko3.month == -1 || Poshalko3.month == Datee.month || Datee.month == -1) &&
            (Poshalko3.year == -1 || Poshalko3.year == Datee.year || Datee.year == -1)) {
            textura.loadFromFile("KASHA.png");
            Kasha.setTexture(textura);
            Window2.draw(Kasha);
        }
        /*
        if ((Poshalko4.day == -1 || Poshalko4.day == Datee.day || Datee.day == -1) &&
            (Poshalko4.month == -1 || Poshalko4.month == Datee.month || Datee.month == -1) &&
            (Poshalko4.year == -1 || Poshalko4.year == Datee.year || Datee.year == -1)) {
            textura.loadFromFile("SHERLOCK.png");
            Sherlock.setTexture(textura);
            Window2.draw(Sherlock);
        }
        */
        while (Window2.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                Window2.close();
            }
            if (event.key.code == sf::Keyboard::Backspace && event.type == sf::Event::KeyPressed) {
                if (Input.size() > 0) {
                    Input.pop_back();
                    Inp.setString(Input);
                }
            } else if (event.type == sf::Event::TextEntered && event.text.unicode != sf::Keyboard::Backspace) {
                if(event.text.unicode != '\b')
                    Input += event.text.unicode;
                Inp.setString(Input);
                Inp.setFillColor({ 0, 0, 0 });
                Inp.setPosition(sf::Vector2f(20, 20 + 50 * float(mxi)));                
            }
            if (event.key.code == sf::Keyboard::Up && event.type == sf::Event::KeyPressed && Input.size() > 0) {
                Frontend::New_note(Input, Datee);
                Notes.push_back(std::make_pair(Dynamic_notes.size() - 1, true));
                mxi++;
                Input.erase();
            }
            
        }
        if (Inp.getString().getSize() == 0) {
            Inp.setFillColor({ 0, 0, 0 });
            Inp.setString(RUS? L"Enter text" : L"Введите текст");
            Inp.setPosition(sf::Vector2f(20, 20 + 50 * float(mxi)));
        }
        rect.setPosition(sf::Vector2f{20, 20 + 50 * float(mxi)});
        Window2.draw(rect);
        Window2.draw(Inp);
        
        
        for (int i = 0; i < Notes.size(); i++) {
            int ii = Notes[i].first;
            if (!Notes[i].second) {
                txt.setString(!RUS? Info[ii].second : Info_RUS[ii].second);
            }
            else {
                std::wstring ss = Dynamic_notes[ii].second.Get_string();
                txt.setString(ss);
            }
            txt.setPosition(sf::Vector2f{20, 20 + 50 * float(i)});
            rect.setPosition(sf::Vector2f{20, 20 + 50 * float(i)});
            Window2.draw(rect);
            Window2.draw(txt);
        }
        Window2.display();
        
    }
}

void Frontend::New_note(std::wstring Input, Frontend::Date Datee) {
    Note nt;
    nt.Set_string(Input);
    Dynamic_notes.push_back(std::make_pair(Datee, nt));
}


void Frontend::Save() {
    std::wofstream Out(L"Save_file.txt", std::ios_base::out);
    if (!Out.is_open()) {
        exit(0);
    }
    std::wstring output;
    for (int i = 0; i < Dynamic_notes.size(); i++) {
        Out << Dynamic_notes[i].first.day << " " << Dynamic_notes[i].first.month << " " << Dynamic_notes[i].first.year << " ";
        output = *Dynamic_notes[i].second.s;
        Out << output;
        Out << '\n';
    }
    Out.close();
}

void Frontend::Load() {
    std::wifstream In(L"Save_file.txt", std::ios_base::in);
    if (!In.is_open()) {
        exit(0);
    }
    std::wstring Load_string;
    while(!In.eof()) {
        std::getline(In, Load_string);
        wchar_t Read;
        int which = 0;
        bool Minus = false;
        Frontend::Date Datee = {0, 0, 0};
        std::wstring Name;
        Note note;
        for (int i = 0; i < Load_string.size() && Load_string[i] != '\n'; i++) {
            Read = Load_string[i];
            if (Read == ' ' && which < 3) {
                which++;
            }
            else {
                if (Read == '-') {
                    Minus = true;
                }
                if (which == 0) {
                    Datee.day *= 10;
                    Datee.day += Read - '0';
                } else if (which == 1) {
                    Datee.month *= 10;
                    Datee.month += Read - '0';
                } else if (which == 2) {
                    Datee.year *= 10;
                    Datee.year += Read - '0';
                } else if (which >= 3) {
                    Name += Read;
                }
            }
            note.Set_string(Name);
        }
        Dynamic_notes.push_back(std::make_pair(Datee, note));
    }
    In.close();
}
