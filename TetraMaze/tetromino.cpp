#include "tetromino.h"

//>-------------------Base tetromino-------------------
CTetroBase::CTetroBase(const string& _shapeName, 
						const vector<vector<bool>>& _initialShape)
	: _shape(_initialShape), _name(_shapeName) {
	findConnections();
}

const vector<vector<bool>>& CTetroBase::getShape() const {
	return _shape;
}

const string& CTetroBase::getName() const {
	return _name;
}

const vector<SConnection>& CTetroBase::getConnections() const {
	return _connections;
}

int CTetroBase::getWidth() const {
	if (_shape.empty()) {
		return 0;
	}

	return static_cast<int>(_shape.front().size());
}

int CTetroBase::getHeight() const {
	if (_shape.empty()) {
		return 0;
	}

	return static_cast<int>(_shape.size());
}

void CTetroBase::rotate() {

	int _y = getHeight();
	int _x = getWidth();
	vector<vector<bool>> _tempShape(_x, vector<bool>(_y, false));

	for (int i = 0; i < _y; i++) {
		for (int j = 0; j < _x; j++) {
			_tempShape[j][_y - 1 - i] = _shape[i][j];
		}
	}

	_shape = _tempShape;
	findConnections();
}

void CTetroBase::mirror() {

	int _y = getHeight();
	int _x = getWidth();
	vector<vector<bool>> _tempShape(_y, vector<bool>(_x, false));

	for (int i = 0; i < _y; i++) {
		for (int j = 0; j < _x; j++) {
			_tempShape[_y - 1 - i][j] = _shape[i][j];
		}
	}

	_shape = _tempShape;
	findConnections();
}

bool CTetroBase::operator==(const CTetroBase& _other) const {
	return _shape == _other._shape;
}


//>-------------------Shepe analyzer------------------
bool CTetroBase::isPassage(int _x, int _y) const {
	if (_x < 0 || _y < 0 ||
		_x >= getWidth() || _y >= getHeight()) {
		return false;
	}

	return !_shape[_y][_x];
}

int CTetroBase::countNeighbours(int _x, int _y) const {
	return
		isPassage(_x, _y - 1) +
		isPassage(_x + 1, _y) +
		isPassage(_x, _y + 1) +
		isPassage(_x - 1, _y);
}

void CTetroBase::findConnections() {
	_connections.clear();

	for (int _y = 0; _y < getHeight(); _y++) {
		for (int _x = 0; _x < getWidth(); _x++) {

			if (isPassage(_x, _y) && countNeighbours(_x, _y) == 1) {

				if (!isPassage(_x, _y - 1) && countNeighbours(_x, _y - 1) == 1) {
					_connections.push_back({ _x, _y, EDirection::UP });
				}

				if (!isPassage(_x, _y + 1) && countNeighbours(_x, _y + 1) == 1) {
					_connections.push_back({ _x, _y, EDirection::DOWN });
				}

				if (!isPassage(_x + 1, _y) && countNeighbours(_x + 1, _y) == 1) {
					_connections.push_back({ _x, _y, EDirection::RIGHT });
				}

				if (!isPassage(_x - 1, _y) && countNeighbours(_x - 1, _y) == 1) {
					_connections.push_back({ _x, _y, EDirection::LEFT });
				}

			}
		}
	}
}

ostream& operator<<(ostream& _out, EDirection _direction) {

	switch (_direction) {
	case EDirection::UP:
		_out << "UP";
		break;
	case EDirection::RIGHT:
		_out << "RIGHT";
		break;
	case EDirection::DOWN:
		_out << "DOWN";
		break;
	case EDirection::LEFT:
		_out << "LEFT";
		break;
	default:
		_out << "UNKNOWN";
		break;
	}

	return _out;
}

//>-------------------Tetromino shapes------------------
CTetrominoI::CTetrominoI() 
	: CTetroBase("I", {
		{ 0, 0, 0, 0 }
	}) {
}

CTetrominoT::CTetrominoT()
	: CTetroBase("T", {
		{ 0, 0, 0 },
		{ 1, 0, 1 }
	}) {
}

CTetrominoL::CTetrominoL()
	: CTetroBase("L", {
		{ 0, 1 },
		{ 0, 1 },
		{ 0, 0 }
	}) {
}

CTetrominoS::CTetrominoS()
	: CTetroBase("S", {
		{ 1, 0, 0 },
		{ 0, 0, 1 }
	}) {
}

//>-------------------Catalogue------------------

const vector<CTetroBase>& CTetroCatalog::getFigures() const {
	return _figures;
}

void CTetroCatalog::addUnique(const CTetroBase& _figure) {
	auto _it = find(_figures.begin(), _figures.end(), _figure);

	if (_it == _figures.end()) {
		_figures.push_back(_figure);
	}
}

void CTetroCatalog::generateOrientations(CTetroBase _figure) {

	for (int i = 0; i < 2; i++) {
		for (int j = 0; j < 4; j++) {

			addUnique(_figure);
			_figure.rotate();
		}

		_figure.mirror();
	}
}

void CTetroCatalog::generateCandidates() {
	_up.clear();
	_right.clear();
	_down.clear();
	_left.clear();

	for (size_t _i = 0; _i < _figures.size(); _i++) {
		const auto& _connections = _figures[_i].getConnections();

		for (size_t _j = 0; _j < _connections.size(); _j++) {
			const SCandidate _candidate{ _i, _j };

			switch (_connections[_j]._direction) {
			case EDirection::UP:
				_up.push_back(_candidate);
				break;
			case EDirection::RIGHT:
				_right.push_back(_candidate);
				break;
			case EDirection::DOWN:
				_down.push_back(_candidate);
				break;
			case EDirection::LEFT:
				_left.push_back(_candidate);
				break;
			}
		}
	}
}

const vector<SCandidate>& CTetroCatalog::getCandidates(
	EDirection _direction) const {

	switch (_direction) {
	case EDirection::UP:
		return _up;
	case EDirection::RIGHT:
		return _right;
	case EDirection::DOWN:
		return _down;
	case EDirection::LEFT:
		return _left;
	}

	throw invalid_argument("Invalid direction.");
}

CTetroCatalog::CTetroCatalog() {
	generateOrientations(CTetrominoI());
	generateOrientations(CTetrominoT());
	generateOrientations(CTetrominoL());
	generateOrientations(CTetrominoS());

	generateCandidates();
}


//>-------------------Friends------------------
ostream& operator<<(ostream& _out, const CTetroBase& _figure) {
	_out << _figure._name << " ["
		<< _figure.getWidth() << "x"
		<< _figure.getHeight() << "]" << endl;

	for (const auto& _row : _figure._shape) {
		for (bool _cell : _row) {
			_out << _cell << " ";
		}
		_out << endl;
	}

	return _out;
}