#include "input.h"

EKey CInput::readSpecialKey() const {

	const int _key = _getch();

	switch (_key) {
	case 72:
		return EKey::UP;
	case 77:
		return EKey::RIGHT;
	case 80:
		return EKey::DOWN;
	case 75:
		return EKey::LEFT;
	default:
		return EKey::UNKNOWN;
	}

}

EKey CInput::readKey() const {

	if (!_kbhit()) {
		return EKey::NONE;
	}

	const int _key = _getch();

	switch (_key) {
	case 0:
	case 224:
		return readSpecialKey();
	case 'w':
	case 'W':
		return EKey::UP;
	case 'd':
	case 'D':
		return EKey::RIGHT;
	case 's':
	case 'S':
		return EKey::DOWN;
	case 'a':
	case 'A':
		return EKey::LEFT;
	case 13:
		return EKey::ENTER;
	case 27:
		return EKey::ESC;
	default:
		return EKey::UNKNOWN;
	}

}