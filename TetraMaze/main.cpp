#include <Windows.h>
#include "main.h"

using namespace std;

int main() {
	SetConsoleOutputCP(CP_UTF8);
	SetConsoleCP(CP_UTF8);

	CGame _game;

	_game.run();

		return 0;
}