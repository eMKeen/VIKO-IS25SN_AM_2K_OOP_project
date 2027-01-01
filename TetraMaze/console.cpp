#include "console.h"
#include <Windows.h>

void CConsole::setCursorPosition(int _x, int _y) const {

    const HANDLE _console =
        GetStdHandle(STD_OUTPUT_HANDLE);

    const COORD _position{
        static_cast<SHORT>(_x),
        static_cast<SHORT>(_y)
    };

    SetConsoleCursorPosition(_console, _position);
}