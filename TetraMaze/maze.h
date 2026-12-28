#pragma once
#include "tetromino.h"
#include <vector>
#include <iostream>
#include <random>

using namespace std;

struct SPosition {
	int _x;
	int _y;
};

class CMaze {
private:
	vector<vector<bool>> _grid;

	SPosition _start;
	SPosition _finish;

public:
	CMaze(int _width, int _height);

	int getWidth() const;
	int getHeight() const;

	bool isInside(int _x, int _y) const;
	bool isPassage(int _x, int _y) const;

	void setCell(int _x, int _y, bool _value);

	friend ostream& operator<<(ostream& _out,
		const CMaze& _maze);

	void setStart(const SPosition& _position);
	void setFinish(const SPosition& _position);

	const SPosition& getStart() const;
	const SPosition& getFinish() const;

};

class CRandomGenerator {
private:
	mt19937 _engine{ random_device{}() };

public:
	int getNumber(int _minValue, int _maxValue);
};

class CMazeGenerator {
private:
	CMaze& _maze;
	const CTetroCatalog& _catalog;
	CRandomGenerator _random;

public:
	CMazeGenerator(CMaze& _targetMaze,
		const CTetroCatalog& _tetroCatalog);

	void placeFigure(const CTetroBase& _figure,
		const SPosition& _position);

	bool isEndReached(const CTetroBase& _figure,
		const SPosition& _position) const;

	bool createFinish(const CTetroBase& _figure,
		const SPosition& _position);

	EDirection getOppositeDirection(EDirection _direction) const;

	SPosition calculatePosition(
		const SConnection& _current,
		const SConnection& _entry) const;

	bool canPlaceFigure(
		const CTetroBase& _figure,
		const SConnection& _current,
		const SConnection& _entry,
		SPosition& _result) const;
};