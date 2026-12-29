#include <iostream>
#include <Windows.h>
#include "main.h"

using namespace std;

int main() {
	SetConsoleOutputCP(CP_UTF8);
	SetConsoleCP(CP_UTF8);

    int _globalX = 1600;
    int _globalY = 300;

    //CMaze _maze(_globalX, _globalY);
    CTetroCatalog _catalog;
    //CMazeGenerator _generator(_maze, _catalog);

    //const bool _result = _generator.generateMainPath();
    int _succeed = 0;
    int _fail = 0;
    int _numberOfAttempts = 5000;
    //cout << _maze << endl;

    //if (_result) {
    //    cout << "Sėkmingai sugeneruotas." << endl;
    //    cout << "START: " << _maze.getStart()._x << ", " << _maze.getStart()._y << endl;
    //    cout << "FINISH: " << _maze.getFinish()._x << ", " << _maze.getFinish()._y << endl;
    //}
    //else {
    //    cout << "Nepavyko užbaigti." << endl;
    //}

    for (int _i = 0; _i < _numberOfAttempts; _i++) {
        CMaze _maze(_globalX, _globalY);
        CMazeGenerator _generator(_maze, _catalog);

        const bool _result = _generator.generateMainPath();

        if (_result) {
            _succeed++;
        }
        else {
            _fail++;
        };

    };

    cout << "Labirinto didis" << endl;
    cout << "X: " << _globalX << endl;
    cout << "Y: " << _globalY << endl;
    cout << "Sėkmingai sugeneruotu: " << _succeed << " iš: " << _numberOfAttempts << endl;
    cout << "Ne sėkmingai sugeruotu: " << _fail << " iš: " << _numberOfAttempts << endl;


		return 0;
}