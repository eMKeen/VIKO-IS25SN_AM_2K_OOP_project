#pragma once
#include "player.h"
#include "graphics.h"
#include <conio.h>

using namespace std;

enum class EKey {
	NONE,
	UP,
	RIGHT,
	DOWN,
	LEFT,
	ENTER,
	ESC,
	UNKNOWN
};

class CInput {
private:
	EKey readSpecialKey() const;

public:
	EKey readKey() const;

};