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

int CMaze::countPassages() const {
	
	int _counter = 0;

	for (const auto& _row : _grid) {
		for (bool _cell : _row) {

			if (!_cell) {
				_counter++;
			}
		}
	}

	return _counter;
}

bool SPosition::operator==(const SPosition& _other) const {

	return _x == _other._x && _y == _other._y;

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

	for (const auto& _figure : _catalog.getFigures()) {
		const int _size = 2 * _figure.getHeight();

		if (_size > _margin) {
			_margin = _size;
		}
	}

}

void CMazeGenerator::placeFigure(const CTetroBase& _figure,
	const SPosition& _position) {

	const auto& _shape = _figure.getShape();
	const int _height = _figure.getHeight();
	const int _width = _figure.getWidth();

	for (int _y = 0; _y < _height; _y++) {
		for (int _x = 0; _x < _width; _x++) {
			if (!_shape[_y][_x]) {
				_maze.setCell(_position._x + _x, _position._y + _y, false);
			}
		}
	}
}

bool CMazeGenerator::isEndReached(const CTetroBase& _figure,
	const SPosition& _position) const {

	const auto& _shape = _figure.getShape();
	const int _finishZoneX = _maze.getWidth() - 2;

	for (int _y = 0; _y < _figure.getHeight(); _y++) {
		for (int _x = 0; _x < _figure.getWidth(); _x++) {

			if (_shape[_y][_x]) {
				continue;
			}

			const int _globalX = _position._x + _x;
			const int _globalY = _position._y + _y;

			if (_globalX >= _finishZoneX &&
				_maze.isInside(_globalX, _globalY)) {
				return true;
			}
		}
	}

	return false;
}

bool CMazeGenerator::createFinish(const CTetroBase& _figure,
	const SPosition& _position) {

	const int _finishX = _maze.getWidth() - 1;
	const int _previousX = _finishX - 1;

	const int _startY = _position._y;
	const int _endY = _startY + _figure.getHeight();

	vector<int> _finishCandidates;

	for (int _y = _startY; _y < _endY; _y++) {

		if (_maze.isPassage(_previousX, _y)) {
			_finishCandidates.push_back(_y);
		}

		_maze.setCell(_finishX, _y, true);
	}

	if (_finishCandidates.empty()) {
		return false;
	}

	const int _lastIndex =
		static_cast<int>(_finishCandidates.size()) - 1;

	const int _randomIndex = _random.getNumber(0, _lastIndex);

	const SPosition _finishPosition{
		_finishX,
		_finishCandidates[_randomIndex]
	};

	_maze.setFinish(_finishPosition);

	return true;
}

EDirection CMazeGenerator::getOppositeDirection(
	EDirection _direction) const {

	switch (_direction) {
	case EDirection::UP:
		return EDirection::DOWN;
	case EDirection::RIGHT:
		return EDirection::LEFT;
	case EDirection::DOWN:
		return EDirection::UP;
	case EDirection::LEFT:
		return EDirection::RIGHT;
	}

	throw invalid_argument("Invalid direction.");
}

SPosition CMazeGenerator::calculatePosition(
	const SConnection& _current,
	const SConnection& _entry) const {

	SPosition _position{
		_current._x - _entry._x,
		_current._y - _entry._y
	};

	switch (_current._direction) {
	case EDirection::UP:
		--_position._y;
		break;
	case EDirection::RIGHT:
		++_position._x;
		break;
	case EDirection::DOWN:
		++_position._y;
		break;
	case EDirection::LEFT:
		--_position._x;
		break;
	default:
		throw invalid_argument("Invalid direction.");
	}

	return _position;
}

bool CMazeGenerator::canPlaceFigure(
	const CTetroBase& _figure,
	const SConnection& _current,
	const SConnection& _entry,
	SPosition& _result,
	bool _isBranch) const {

	if (!_maze.isPassage(_current._x, _current._y)) {
		return false;
	}
	if (_entry._direction !=
		getOppositeDirection(_current._direction)) {
		return false;
	}

	const SPosition _position =
		calculatePosition(_current, _entry);

	const auto& _shape = _figure.getShape();

	const int _width = _maze.getWidth();
	const int _height = _maze.getHeight();

	bool _entryConnected = false;

	for (int _y = 0; _y < _figure.getHeight(); _y++) {
		for (int _x = 0; _x < _figure.getWidth(); _x++) {
			if (_shape[_y][_x]) {
				continue;
			}

			const int _gx = _position._x + _x;
			const int _gy = _position._y + _y;

			if (_gx <= 0 || _gy < 0 || _gy >= _height) {
				return false;
			}
			if (_isBranch && _gx > _width - 3) {
				return false;
			}
			if (_gx >= _width) {
				continue;
			}
			if (_maze.isPassage(_gx, _gy)) {
				return false;
			}

			const int _neighbours =
				_maze.isPassage(_gx, _gy - 1) +
				_maze.isPassage(_gx + 1, _gy) +
				_maze.isPassage(_gx, _gy + 1) +
				_maze.isPassage(_gx - 1, _gy);

			if (_x == _entry._x && _y == _entry._y) {
				if (_neighbours != 1 || _gx == _width - 1) {
					return false;
				}

				_entryConnected = true;
			}
			else if (_neighbours != 0) {
				return false;
			}
		}
	}

	if (!_entryConnected) {
		return false;
	}

	_result = _position;

	return true;
}

bool CMazeGenerator::tryPlaceNextFigure(
	const SConnection& _current,
	SCandidate& _selected,
	SPosition& _position,
	bool _isBranch) {

	const EDirection _direction = getOppositeDirection(_current._direction);
	auto _candidates = _catalog.getCandidates(_direction);

	_random.shuffleItems(_candidates);

	for (const auto& _candidate : _candidates) {
		const auto& _figure = _catalog.getFigures()[_candidate._figureIndex];
		const auto& _entry = _figure.getConnections()[_candidate._connectionIndex];

		if (canPlaceFigure(
			_figure,
			_current,
			_entry,
			_position,
			_isBranch)) {

			placeFigure(_figure, _position);

			_selected = _candidate;

			return true;
		}
	}
	return false;
}


bool CMazeGenerator::hasValidCandidate(
	const SConnection& _exit) const {

	const auto _direction = getOppositeDirection(_exit._direction);

	for (const auto& _candidate : _catalog.getCandidates(_direction)) {
		const auto& _figure = _catalog.getFigures().at(_candidate._figureIndex);
		const auto& _entry = _figure.getConnections().at(_candidate._connectionIndex);

		SPosition _testPosition{};

		if (canPlaceFigure(
			_figure,
			_exit,
			_entry,
			_testPosition)) {

			return true;
		}
	}

	return false;
}

bool CMazeGenerator::selectNextConnection(
	const SCandidate& _selected,
	const SPosition& _position,
	SConnection& _next) {

	auto _free = getFreeConnections(_selected, _position);

	_random.shuffleItems(_free);

	for (size_t _i = 0; _i < _free.size(); _i++) {
		const auto& _exit = _free[_i];

		if (_exit._direction == EDirection::LEFT) {
			continue;
		}

		const bool _nearEdge = _exit._y < _margin ||
			_exit._y >= _maze.getHeight() - _margin;

		if (_nearEdge && _exit._direction != EDirection::RIGHT) {
			continue;
		}

		if (!hasValidCandidate(_exit)) {
			continue;
		}

		_next = _exit;

		for (size_t _j = 0; _j < _free.size(); _j++) {
			if (_j != _i) {
				_availableConnections.push_back(_free[_j]);
			}
		}

		return true;
	}

	for (const auto& _exit : _free) {
		_availableConnections.push_back(_exit);
	}

	return false;
}

bool CMazeGenerator::findAlternativeConnection(SConnection& _next) {

	int _bestIndex = -1;
	int _bestX = -1;

	const int _size = static_cast<int>(_availableConnections.size());

	for (int _i = 0; _i < _size; _i++) {

		const auto& _connection = _availableConnections[_i];

		if (_connection._direction != EDirection::RIGHT) {
			continue;
		}

		if (_connection._x <= _bestX) {
			continue;
		}

		if (hasValidCandidate(_connection)) {
			_bestIndex = _i;
			_bestX = _connection._x;
		}
	}

	if (_bestIndex == -1) {
		return false;
	}

	_next = _availableConnections[_bestIndex];
	_availableConnections.erase(_availableConnections.begin() + _bestIndex);

	return true;
}

bool CMazeGenerator::generateMainPath() {

	const int _heigt = _maze.getHeight();

	if (_heigt <= 2 * _margin || _maze.getWidth() < 3) {
		return false;
	}

	_availableConnections.clear();

	const int _startY = _random.getNumber(_margin, _heigt - _margin - 1);

	_maze.setStart({ 0, _startY });

	SConnection _current{
		0,
		_startY,
		EDirection::RIGHT };

	while (true) {
		SCandidate _selected{};
		SPosition _position{};

		if (!tryPlaceNextFigure(
			_current,
			_selected,
			_position)) {

			if (!findAlternativeConnection(_current)) {
				return false;
			}

			continue;
		}

		const auto& _figure = _catalog.getFigures().at(_selected._figureIndex);

		if (isEndReached(_figure, _position)) {
			
			return createFinish(_figure, _position);
		}

		SConnection _next{};

		if (!selectNextConnection(
			_selected,
			_position,
			_next)) {

			if (!findAlternativeConnection(_current)) {
				return false;
			}
		}

		_current = _next;
	}

}

vector<SConnection> CMazeGenerator::getFreeConnections(
	const SCandidate& _selected,
	const SPosition& _position) const {

	const auto& _figure = _catalog.getFigures().at(_selected._figureIndex);
	const auto& _connections = _figure.getConnections();

	vector<SConnection> _free;

	for (size_t _i = 0; _i < _connections.size(); _i++) {
		if (_i == _selected._connectionIndex) {
			continue;
		}

		SConnection _exit = _connections[_i];

		_exit._x = _exit._x + _position._x;
		_exit._y = _exit._y + _position._y;

		if (_maze.isPassage(_exit._x, _exit._y)) {
			_free.push_back(_exit);
		}
	}

	return _free;
}

void CMazeGenerator::generateBranches() {

	while (!_availableConnections.empty()) {

		const int _last = static_cast<int>(_availableConnections.size()) - 1;
		const int _index = _random.getNumber(0, _last);

		vector<SConnection> _local{ _availableConnections[_index] };

		_availableConnections[_index] = _availableConnections.back();
		_availableConnections.pop_back();

		while (!_local.empty()) {

			const SConnection _current = _local.back();
			_local.pop_back();

			SCandidate _selected{};
			SPosition _position{};

			if (!tryPlaceNextFigure(
				_current,
				_selected,
				_position,
				true)) {
				continue;
			}

			for (const auto& _exit : _local) {
				_availableConnections.push_back(_exit);
			}

			_local = getFreeConnections(
				_selected,
				_position);

			_random.shuffleItems(_local);
		}
	}
}

bool CMazeGenerator::generate() {

	const int _maxAttempts = 3;

	for (int _attempt = 0; _attempt < _maxAttempts; _attempt++) {

		if (_attempt > 0) {
			_maze = CMaze(_maze.getWidth(), _maze.getHeight());
		}

		if (generateMainPath()) {

			_mainPathLength = _maze.countPassages();

			generateBranches();
			return true;
		}
	}

	return false;
}

int CMazeGenerator::getMainPathLenght() const {
	
	return _mainPathLength;
}

//>-------------------Random Generator------------------

int CRandomGenerator::getNumber(int _minValue, int _maxValue) {

	uniform_int_distribution<int> _range(_minValue, _maxValue);

	return _range(_engine);
}