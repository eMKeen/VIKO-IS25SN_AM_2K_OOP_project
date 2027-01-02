#pragma once
#include "input.h"
#include "meniu.h"
#include "graphics.h"
#include "main.h"
#include "player.h"
#include "timer.h"
#include "tetromino.h"
#include <string>

using namespace std;

enum class EGameResult {
    FINISHED,
    RESTART,
    EXIT,
    TIMEOUT,
    GENERATION_FAILED
};


class CGame {
private:
    CInput _input;
    CTetroCatalog _catalog;

    string _playerName;

    int runMenu(CMenu& _menu,
        const SSize& _area = { 0, 0 });

    EGameResult startGame();
    EGameResult playGame();

public:

    void run();

};