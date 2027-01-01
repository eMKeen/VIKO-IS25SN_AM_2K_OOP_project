#pragma once
#include <chrono>
#include <iomanip>

using namespace std;

enum class ETimerState {
    STOPPED,
    RUNNING,
    PAUSED
};

struct STime {
    int _hours;
    int _minutes;
    int _seconds;

    friend ostream& operator<<(ostream& _out, const STime& _time);
};

class CTimer {
private:
    chrono::steady_clock::time_point _startTime{};
    chrono::steady_clock::duration _elapsedTime{};

    ETimerState _state{ ETimerState::STOPPED };

public:
    void start();
    void pause();
    void resume();
    void stop();

    int getElapsedTime() const;

    STime getTime() const;

    ETimerState getState() const;
};