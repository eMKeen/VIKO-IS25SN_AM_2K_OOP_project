#include <iostream>
#include <Windows.h>
#include "main.h"

using namespace std;

int main() {
	SetConsoleOutputCP(CP_UTF8);
	SetConsoleCP(CP_UTF8);

    /*

    int _globalX = 100;
    int _globalY = 25;

    //CMaze _maze(_globalX, _globalY);
    CTetroCatalog _catalog;
    //CMazeGenerator _generator(_maze, _catalog);

    //const bool _result = _generator.generateMainPath();
    int _succeed = 0;
    int _fail = 0;
    int _numberOfAttempts = 1;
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

    int _mainPassage = 0;
    int _mazePassage = 0;

    for (int _i = 0; _i < _numberOfAttempts; _i++) {
        CMaze _maze(_globalX, _globalY);
        CMazeGenerator _generator(_maze, _catalog);

        _start = chrono::steady_clock::now();

        if (_generator.generate()) {
            _end = chrono::steady_clock::now();
            _succeed++;

            _mainPassage = _generator.getMainPathLenght();
            _mazePassage = _maze.countPassages();

            cout << _maze << endl;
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

    cout << "Vidutinis bandimų generavimo laikas: " << _averangeTime << "ms" << endl;
    cout << "Visų bandimų generavimo laikas: " << _duration << endl;

    cout << "Pagrindinio kelio ilgis: " << _mainPassage << " langleių" << endl;
    cout << "Viso labirinto ilgis: " << _mazePassage << " langelių" << endl;


    */


    
    int _globalX = 200;
    int _globalY = 100;

    CMaze _maze(_globalX, _globalY);
    CTetroCatalog _catalog;
    CMazeGenerator _generator(_maze, _catalog);

    if (!_generator.generate()) {
        cout << "Nepavyko sugeneruoti labirinto." << endl;
        return 1;
    }



    CPlayer _player(_maze);
    CCamera _camera(_player.getPosition());
    CRender _render(_maze, _player, _camera);
    CInput _input;
    CTimer _timer;



    CMenu _pauseMenu("Žaidimas sustabdytas", {
        "Tęsti",
        "Žaisti iš naujo",
        "Nutraukti žaidimą"
        });

    CMenuRender _pauseMenuRender(_pauseMenu);

    _render.draw();

    Sleep(2000);

    _pauseMenuRender.draw(_render.getSize());

    Sleep(2000);

    _pauseMenu.moveDown();

    _pauseMenuRender.draw(_render.getSize());

    Sleep(2000);

    _render.draw();

    //bool _running = true;
    //int _lastSecond = 0;
    //_timer.start();

    //while (_running) {

    //    const EKey _key = _input.readKey();
    //    bool _moved = false;

    //    switch (_key) {
    //    case EKey::UP:
    //        _moved = _player.move(EDirection::UP);
    //        break;
    //    case EKey::RIGHT:
    //        _moved = _player.move(EDirection::RIGHT);
    //        break;
    //    case EKey::DOWN:
    //        _moved = _player.move(EDirection::DOWN);
    //        break;
    //    case EKey::LEFT:
    //        _moved = _player.move(EDirection::LEFT);
    //        break;
    //    case EKey::ESC:
    //        _running = false;
    //        break;
    //    default:
    //        break;
    //    }

    //    if (_moved) {

    //        _camera.update(_player.getPosition());
    //        _render.draw();

    //        if (_player.isFinished()) {
    //            cout << "Labirintas įveiktas!" << endl;
    //            _running = false;
    //            _timer.stop();
    //        }
    //    }

    //    const int _currentSecond = _timer.getElapsedTime();

    //    if (_moved || _currentSecond != _lastSecond) {

    //        _render.drawInfo(_timer.getTime());

    //        _lastSecond = _currentSecond;

    //    }

    //    Sleep(10);

    //}

		return 0;
}