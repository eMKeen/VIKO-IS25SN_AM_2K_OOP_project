#include "timer.h"

void CTimer::start() {

	_elapsedTime = chrono::steady_clock::duration::zero();

	_startTime = chrono::steady_clock::now();
	_state = ETimerState::RUNNING;

}

void CTimer::stop() {

	if (_state != ETimerState::RUNNING) {
		return;
	}

	_elapsedTime = chrono::steady_clock::now() - _startTime;
	_state = ETimerState::STOPPED;

}

void CTimer::pause() {

	if (_state != ETimerState::RUNNING) {
		return;
	}

	_elapsedTime = chrono::steady_clock::now() - _startTime;
	_state = ETimerState::PAUSED;

}

void CTimer::resume() {

	if (_state != ETimerState::PAUSED) {
		return;
	}

	_startTime = chrono::steady_clock::now() - _elapsedTime;
	_state = ETimerState::RUNNING;
}

STime CTimer::getTime() const {

	const int _totalSeconds = getElapsedTime();

	STime _time;

	_time._hours = _totalSeconds / 3600;
	_time._minutes = (_totalSeconds % 3600) / 60;
	_time._seconds = _totalSeconds % 60;

	return _time;
}

int CTimer::getElapsedTime() const {

	chrono::steady_clock::duration _duration = _elapsedTime;

	if (_state == ETimerState::RUNNING) {
		_duration = chrono::steady_clock::now() - _startTime;
	}

	return static_cast<int>(chrono::duration_cast
		<chrono::seconds>(_duration).count());

}

ETimerState CTimer::getState() const {
	
	return _state;
}

//>-------------------Friends------------------

ostream& operator<<(ostream& _out, const STime& _time) {

	const char _oldFill = _out.fill('0');

	_out << setw(2) << _time._hours << ":"
		<< setw(2) << _time._minutes << ":"
		<< setw(2) << _time._seconds;

	_out.fill(_oldFill);

	return _out;
}