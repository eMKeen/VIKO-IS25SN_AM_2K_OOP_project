#pragma once
#include "tetromino.h"
#include <vector>
#include <iostream>
#include <random>
#include <algorithm>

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

	template <typename T>
	void shuffleItems(vector<T>& _items) {
		shuffle(_items.begin(), _items.end(), _engine);
	}
};

class CMazeGenerator {
private:
	CMaze& _maze;
	const CTetroCatalog& _catalog;
	CRandomGenerator _random;

	int _margin{ 0 };
	vector<SConnection> _mainConnections;

	bool hasValidCandidate(const SConnection& _exit) const;
	bool findAlternativeConnection(SConnection& _next);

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

	bool tryPlaceNextFigure(
		const SConnection& _current,
		SCandidate& _selected,
		SPosition& _position);

	bool generateMainPath();
	bool generate();

	//>-----TEMP------
	bool selectNextConnection(
		const SCandidate& _selected,
		const SPosition& _position,
		SConnection& _next);

};