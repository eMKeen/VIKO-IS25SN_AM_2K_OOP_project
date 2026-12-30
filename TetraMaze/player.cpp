#include "player.h"

//>-------------------Player------------------

CPlayer::CPlayer(const CMaze& _targetMaze) 
	: _position(_targetMaze.getStart()), _maze(_targetMaze) {}

const SPosition& CPlayer::getPosition() const {
	return _position;

}

int CPlayer::getSteps() const {
	return _steps;

}

bool CPlayer::isFinished() const {
	return _position == _maze.getFinish();

}

bool CPlayer::move(EDirection _direction) {

	SPosition _nextPosition = _position;

	switch (_direction) {
	case EDirection::UP:
		--_nextPosition._y;
		break;
	case EDirection::RIGHT:
		++_nextPosition._x;
		break;
	case EDirection::DOWN:
		++_nextPosition._y;
		break;
	case EDirection::LEFT:
		--_nextPosition._x;
		break;
	default:
		throw invalid_argument("Invalid direction.");
	}

	if (_maze.isPassage(_nextPosition._x, _nextPosition._y)) {

		_position = _nextPosition;
		_steps++;

		return true;
	}

	return false;

}