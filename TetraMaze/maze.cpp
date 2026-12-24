#include "maze.h"


//>-------------------Maze------------------
CMaze::CMaze(int _width, int _height) 
	: _grid(_height, vector<bool>(_width, true)),
	_start{ -1, -1 },
	_finish{ -1, -1 } {
}

int CMaze::getHeight() const {
	if (_grid.empty()) {
		return 0;
	}

	return static_cast<int>(_grid.size());
}

int CMaze::getWidth() const {
	if (_grid.empty()) {
		return 0;
	}

	return static_cast<int>(_grid.front().size());
}

bool CMaze::isInside(int _x, int _y) const {

	return _x >= 0 
		&& _y >= 0 
		&& _x < getWidth() 
		&& _y < getHeight();
}

bool CMaze::isPassage(int _x, int _y) const {
	if (isInside(_x, _y)) {
		return !_grid[_y][_x];
	}

	return false;
}

void CMaze::setCell(int _x, int _y, bool _value) {
	if (isInside(_x, _y)) {
		_grid[_y][_x] = _value;
	}
}

void CMaze::setStart(const SPosition& _position) {
	if (isInside(_position._x, _position._y)) {
		_start = _position;

		setCell(_position._x, _position._y, false);
	}
}

void CMaze::setFinish(const SPosition& _position) {
	if (isInside(_position._x, _position._y)) {
		_finish = _position;

		setCell(_position._x, _position._y, false);
	}
}

const SPosition& CMaze::getStart() const {
	return _start;
}

const SPosition& CMaze::getFinish() const {
	return _finish;
}

//>-------------------Friends------------------
ostream& operator<<(ostream& _out, const CMaze& _maze) {
	_out << "Maze: ["
		<< _maze.getWidth() << "x"
		<< _maze.getHeight() << "]" << endl;

	for (const auto& _row : _maze._grid) {
		for (bool _cell : _row) {
			_out << (_cell ? '#' : ' ');
		}
		_out << endl;
	}

	return _out;
}

//>-------------------Maze Generator------------------

CMazeGenerator::CMazeGenerator(CMaze& _targetMaze,
	const CTetroCatalog& _tetroCatalog) 
	: _maze(_targetMaze), _catalog(_tetroCatalog) {

}