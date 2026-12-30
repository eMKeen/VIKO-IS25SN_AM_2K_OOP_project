#include <iostream>
#include <Windows.h>
#include "main.h"

using namespace std;

int main() {
	SetConsoleOutputCP(CP_UTF8);
	SetConsoleCP(CP_UTF8);

    int _globalX = 1600;
    int _globalY = 600;

    //CMaze _maze(_globalX, _globalY);
    CTetroCatalog _catalog;
    //CMazeGenerator _generator(_maze, _catalog);

    //const bool _result = _generator.generateMainPath();
    int _succeed = 0;
    int _fail = 0;
    int _numberOfAttempts = 5;
    //cout << _maze << endl;

    //if (_result) {
    //    cout << "Sėkmingai sugeneruotas." << endl;
    //    cout << "START: " << _maze.getStart()._x << ", " << _maze.getStart()._y << endl;
    //    cout << "FINISH: " << _maze.getFinish()._x << ", " << _maze.getFinish()._y << endl;
    //}
    //else {
    //    cout << "Nepavyko užbaigti." << endl;
    //}



    //if (_generator.generate()) {

    //    cout << "Pagrindinis kelias" << endl;
    //    cout << _maze << endl;
    //}
    //else {
    //    cout << "Nepavyko sugeneruoti pagrindinio kelio."
    //        << endl;
    //}

    chrono::steady_clock::time_point _start;
    chrono::steady_clock::time_point _end;
    chrono::milliseconds _duration;

    chrono::steady_clock::time_point _globalStart;
    chrono::steady_clock::time_point _globalEnd;

    _globalStart = chrono::steady_clock::now();

    for (int _i = 0; _i < _numberOfAttempts; _i++) {
        CMaze _maze(_globalX, _globalY);
        CMazeGenerator _generator(_maze, _catalog);

        _start = chrono::steady_clock::now();

        if (_generator.generate()) {
            _end = chrono::steady_clock::now();
            _succeed++;
        }
        else {
            _end = chrono::steady_clock::now();
            _fail++;
        };

        _duration = chrono::duration_cast<chrono::milliseconds>(_end - _start);

        cout << "Sėkmingai sugeneruotu: " << _succeed << " iš: " << _i + 1 << " || "
             << "Ne sėkmingai sugeruotu: " << _fail << " iš: " << _i + 1 << " || "
            << "Generavimo laikas: " << _duration << endl;
    };

    _globalEnd = chrono::steady_clock::now();

    _duration = chrono::duration_cast<chrono::milliseconds>(_globalEnd - _globalStart);

    int _averangeTime = static_cast<int>(_duration.count()) / _numberOfAttempts;

    cout << "Labirinto didis" << endl;
    cout << "X: " << _globalX << endl;
    cout << "Y: " << _globalY << endl;
    cout << "Sėkmingai sugeneruotu: " << _succeed << " iš: " << _numberOfAttempts << endl;
    cout << "Ne sėkmingai sugeruotu: " << _fail << " iš: " << _numberOfAttempts << endl;

    cout << "Vidurinis bandimų generavimo laikas: " << _averangeTime << "ms" << endl;
    cout << "Visų bandimų generavimo laikas: " << _duration << endl;


		return 0;
}