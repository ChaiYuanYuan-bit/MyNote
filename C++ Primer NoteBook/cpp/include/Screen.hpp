#ifndef SCREEN_H
#define SCREEN_H

#include <string>

class Screen
{
public:
    typedef std::string::size_type pos;
    char get_cursor() const { return contents[cursor]; }
    char get(pos, pos) const {};
    using Action = char (Screen::*)(Screen::pos, Screen::pos) const;
    using MOVE = Screen &(Screen::*)();
    Screen &action(Screen &, Action = &Screen::get) {}
    Screen &home() {}
    Screen &forward() {}
    Screen &back() {}
    Screen &up() {}
    Screen &down() {}
    enum Directions
    {
        HOME,
        FORWARD,
        BACK,
        UP,
        DOWN
    };
    Screen &move(Directions cm) { return (this->*Menu[cm])(); }
    static const std::string Screen::*data() { return &Screen ::contents; }

private:
    static MOVE Menu[];
    std::string contents;
    pos cursor;
    pos height, with;
};

#endif