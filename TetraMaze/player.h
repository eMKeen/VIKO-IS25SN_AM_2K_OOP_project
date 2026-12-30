#pragma once
#include "maze.h"

using namespace std;

class CPlayer {
private:
	SPosition _position;
	const CMaze& _maze;

	int _steps{ 0 };

public:
	CPlayer(const CMaze& _targetMaze);

	const SPosition& getPosition() const;
	int getSteps() const;

	bool move(EDirection _direction);
	bool isFinished() const;
};