#pragma once
#include "maze.h"
#include "player.h"
#include <string>
#include <iostream>
#include "console.h"
#include "timer.h"
#include "meniu.h"

using namespace std;

class CCamera {
private:
	SPosition _position;

	int _width{ 31 };
	int _height{ 15 };

public:
	CCamera(const SPosition& _targetPosition);
	
	const SPosition& getPosition() const;

	void update(const SPosition& _targetPosition);

	int getWidth() const;
	int getHeight() const;
};

class CFormation {
public:
	static int lithuanianLetters(const string& _text);

	static string fitText(const string& _text,
		int _width);

	static string centerText(const string& _text,
		int _width);
};

struct SSize {
	int _width;
	int _height;
};

class CRenderBase {
protected:
	CConsole _console;
	
	virtual string buildFrame() const = 0;

public:
	virtual ~CRenderBase() = default;

	virtual SSize getSize() const = 0;

	void draw(const SSize& _area = { 0 , 0 }) const;
};

class CRender : public CRenderBase {
private:
	const CMaze& _maze;
	const CPlayer& _player;
	const CCamera& _camera;

	const int _cellWidth{ 5 };
	const int _cellHeight{ 3 };

	string getCellRow(const SPosition& _position,
		int _row) const;

	string buildFrame() const override;

public:
	CRender(const CMaze& _targetMaze,
		const CPlayer& _targetPlayer,
		const CCamera& _targetCamera);

	SSize getSize() const override;

	void drawInfo(const STime& _time) const;

};

class CMenuRender : public CRenderBase {
private:
	const CMenu& _menu;

	int _width{ 35 };

	string buildFrame() const override;

public:
	CMenuRender(const CMenu& _targetMenu);

	SSize getSize() const override;

};