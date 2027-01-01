#include "graphics.h"
#include <sstream>
#include <algorithm>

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

//>-------------------Formation------------------

int CFormation::lithuanianLetters(const string& _text) {

	int _length{ 0 };

	for (unsigned char _letter : _text) {
		if ((_letter & 0b11000000) != 0b10000000) {
			_length++;
		}
	}

	return _length;
}

string CFormation::fitText(const string& _text,	int _width) {

	int _spaces = _width - lithuanianLetters(_text);

	if (_spaces < 0) {
		_spaces = 0;
	}

	return _text + string(_spaces, ' ');
}

string CFormation::centerText(const string& _text, int _width) {

	const int _spaces = _width - lithuanianLetters(_text);

	if (_spaces <= 0) {
		return _text;
	}

	const int _leftPadding = _spaces / 2;
	const int _rightPadding = _spaces - _leftPadding;

	return string(_leftPadding, ' ') + _text + string(_rightPadding, ' ');
}


//>-------------------Render Base------------------

void CRenderBase::draw(const SSize& _area) const {

	const SSize _size = getSize();

	const SPosition _position{
		max(0, (_area._width - _size._width) / 2),
		max(0, (_area._height - _size._height) / 2)
	};

	const string _frame = buildFrame();

	istringstream _stream(_frame);

	string _line;

	int _y = _position._y;

	while (getline(_stream, _line)) {
		_console.setCursorPosition(_position._x, _y);

		cout << _line << flush;

		_y++;
	}
}

//>-------------------Render------------------

CRender::CRender(const CMaze& _targetMaze,
	const CPlayer& _targetPlayer,
	const CCamera& _targetCamera)
	: _maze(_targetMaze), 
	_player(_targetPlayer), 
	_camera(_targetCamera) {
}

SSize CRender::getSize() const {
	return {
		_camera.getWidth() * _cellWidth,
		_camera.getHeight() * _cellHeight
	};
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

void CRender::drawInfo(const STime& _time) const {

	const int _infoY = _camera.getHeight() * _cellHeight + 1;

	_console.setCursorPosition(0, _infoY);

	cout << "Laikas: " << _time
		<< "       Žingsniai: " << _player.getSteps()
		<< "       " << flush;

}


CMenuRender::CMenuRender(const CMenu& _targetMenu)
	: _menu(_targetMenu){ }

SSize CMenuRender::getSize() const {
	const int _itemsCount = static_cast<int>(_menu.getItems().size());

	return {
		_width + 4,
		_itemsCount + 10
	};
}

string CMenuRender::buildFrame() const {

	string _buffer;

	const string& _title = _menu.getTitle();
	const vector<string>& _items = _menu.getItems();

	const int _numberOfItems = static_cast<int>(_items.size());

	const int _selectedIndex = _menu.getSelectedIndex();

	const string _emptyOuterRow = string(_width + 4, ' ') + "\n";
	const string _border = " +" + string(_width, '-') + "+ \n";
	const string _emptyRow = " |" + string(_width, ' ') + "| \n";

	const string _titleRow = " |" + CFormation::centerText(_title, _width) + "| \n";
	
	_buffer =
		_emptyOuterRow +
		_border +
		_emptyRow +
		_titleRow +
		_emptyRow +
		_border +
		_emptyRow;

	for (int _i = 0; _i < _numberOfItems; _i++) {

		const string _prefix = (_i == _selectedIndex) ? " -> " : "    ";

		const string _menuRow = _prefix + _items[_i];

		_buffer += " |" + CFormation::fitText(_menuRow, _width) + "| \n";
	}

	_buffer +=
		_emptyRow +
		_border +
		_emptyOuterRow;

	return _buffer;
}