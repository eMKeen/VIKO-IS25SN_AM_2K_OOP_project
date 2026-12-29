#include <iostream>
#include <Windows.h>
#include "main.h"

using namespace std;

int main() {
	SetConsoleOutputCP(CP_UTF8);
	SetConsoleCP(CP_UTF8);



    CMaze _maze(300, 100);
    CTetroCatalog _catalog;
    CMazeGenerator _generator(_maze, _catalog);

    const bool _result = _generator.generateMainPath();

    cout << _maze << endl;

    if (_result) {
        cout << "Sėkmingai sugeneruotas." << endl;
        cout << "START: " << _maze.getStart()._x << ", " << _maze.getStart()._y << endl;
        cout << "FINISH: " << _maze.getFinish()._x << ", " << _maze.getFinish()._y << endl;
    }
    else {
        cout << "Nepavyko užbaigti." << endl;
    }


		return 0;
}