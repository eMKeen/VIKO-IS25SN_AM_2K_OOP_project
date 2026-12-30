#include "graphics.h"

//>-------------------Camera------------------

CCamera::CCamera(const SPosition& _targetPosition) {
	update(_targetPosition);
}

const SPosition& CCamera::getPosition() const {
	return _position;

}

int CCamera::getWidth() const {
	return _width;

}

int CCamera::getHeight() const {
	return _height;

}

void CCamera::update(const SPosition& _targetPosition) {

	int _halfWidth = getWidth() / 2;
	int _halfHeight = getHeight() / 2;

	_position._x = _targetPosition._x - _halfWidth;
	_position._y = _targetPosition._y - _halfHeight;

}

//>-------------------Render------------------

CRender::CRender(const CMaze& _targetMaze,
	const CPlayer& _targetPlayer,
	const CCamera& _targetCamera)
	: _maze(_targetMaze), 
	_player(_targetPlayer), 
	_camera(_targetCamera) {
}

string CRender::getCellRow(const SPosition& _position,
	int _row) const {

	const bool _isInside = 
		_maze.isInside(_position._x, _position._y);

	if (!_isInside) {
		return string(_cellWidth, '.');
	}

	const bool _isPassage =
		_maze.isPassage(_position._x, _position._y);

	if (!_isPassage) {
		return string(_cellWidth, '#');
	}

	string _cell(_cellWidth, ' ');

	const bool _isMiddleRow =
		_row == _cellHeight / 2;

	if (!_isMiddleRow) {
		return _cell;
	}

	const bool _playerInside = 
		_player.getPosition() == _position;

	const bool _isAtStart =
		_maze.getStart() == _position;

	const bool _isAtFinish = 
		_maze.getFinish() == _position;

	if (_playerInside) {
		_cell[_cellWidth / 2] = '@';
	}
	else if (_isAtStart) {
		_cell[_cellWidth / 2] = 'S';
	}
	else if (_isAtFinish) {
		_cell[_cellWidth / 2] = 'F';
	}

	return _cell;

}

string CRender::buildFrame() const {

	string _buffer;

	const SPosition& _position = _camera.getPosition();

	for (int _y = 0; _y < _camera.getHeight(); _y++) {

		for (int _row = 0; _row < _cellHeight; _row++) {

			for (int _x = 0; _x < _camera.getWidth(); _x++) {

				SPosition _globalPosition;

				_globalPosition._x = _position._x + _x;
				_globalPosition._y = _position._y + _y;

				_buffer += getCellRow(_globalPosition, _row);
			}

			_buffer += '\n';
		}
	}

	return _buffer;
}


void CRender::draw() const {
	cout << buildFrame();
}