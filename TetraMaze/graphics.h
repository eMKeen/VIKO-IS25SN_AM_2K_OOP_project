#pragma once
#include "maze.h"
#include "player.h"
#include <string>
#include <iostream>

using namespace std;

class CCamera {
private:
	SPosition _position;

	int _width{ 21 };
	int _height{ 11 };

public:
	CCamera(const SPosition& _targetPosition);
	
	const SPosition& getPosition() const;

	void update(const SPosition& _targetPosition);

	int getWidth() const;
	int getHeight() const;
};

class CRender {
private:
	const CMaze& _maze;
	const CPlayer& _player;
	const CCamera& _camera;

	const int _cellWidth{ 5 };
	const int _cellHeight{ 3 };

	string getCellRow(const SPosition& _position,
		int _row) const;

	string buildFrame() const;

public:
	CRender(const CMaze& _targetMaze,
		const CPlayer& _targetPlayer,
		const CCamera& _targetCamera);

	void draw() const;
};