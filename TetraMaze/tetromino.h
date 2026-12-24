#pragma once
#include <vector>
#include <string>
#include <iostream>
#include <algorithm>

using namespace std;

enum class EDirection {
	UP,
	RIGHT,
	DOWN,
	LEFT
};

ostream& operator<<(ostream& _out, EDirection _direction);

struct SConnection {
	int _x;
	int _y;
	EDirection _direction;
};

class CTetroBase {
private:
	vector<vector<bool>> _shape;
	string _name;
	vector<SConnection> _connections;

	bool isPassage(int _x, int _y) const;
	int countNeighbours(int _x, int _y) const;
	void findConnections();

protected:
	CTetroBase(const string& _shapeName,
		const vector<vector<bool>>& _initialShape);

public:
	virtual ~CTetroBase() = default;

	const vector<vector<bool>>& getShape() const;
	const string& getName() const;
	const vector<SConnection>& getConnections() const;

	int getWidth() const;
	int getHeight() const;

	friend ostream& operator<<(ostream& _out,
		const CTetroBase& _figure);

	void rotate();
	void mirror();

	bool operator==(const CTetroBase& _other) const;
};


class CTetrominoI : public CTetroBase {
public:
	CTetrominoI();

};


class CTetrominoT : public CTetroBase {
public:
	CTetrominoT();

};


class CTetrominoL : public CTetroBase {
public:
	CTetrominoL();

};


class CTetrominoS : public CTetroBase {
public:
	CTetrominoS();

};


class CTetroCatalog {
private:
	vector<CTetroBase> _figures;

	void generateOrientations(CTetroBase _figure);
	void addUnique(const CTetroBase& _figure);

public:
	CTetroCatalog();

	const vector<CTetroBase>& getFigures() const;

};