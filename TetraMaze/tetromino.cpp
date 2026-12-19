#include "tetromino.h"

//>-------------------Base tetromino-------------------
CTetroBase::CTetroBase(const string& _shapeName, 
						const vector<vector<bool>>& _initialShape)
	: _shape(_initialShape), _name(_shapeName) {
}

const vector<vector<bool>>& CTetroBase::getShape() const {
	return _shape;
}

const string& CTetroBase::getName() const {
	return _name;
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