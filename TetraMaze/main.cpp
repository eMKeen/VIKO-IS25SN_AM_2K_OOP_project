#include <iostream>
#include <Windows.h>
#include "main.h"

using namespace std;

int main() {
	SetConsoleOutputCP(CP_UTF8);
	SetConsoleCP(CP_UTF8);

	CTetrominoI _figureI;
	CTetrominoT _figureT;
	CTetrominoL _figureL;
	CTetrominoS _figureS;

	//cout << _figureI.getName() << endl;
	//cout << _figureI.getWidth() << endl;
	//cout << _figureI.getHeight() << endl;

	//cout << _figureT.getName() << endl;
	//cout << _figureT.getWidth() << endl;
	//cout << _figureT.getHeight() << endl;

	//cout << _figureL.getName() << endl;
	//cout << _figureL.getWidth() << endl;
	//cout << _figureL.getHeight() << endl;

	//cout << _figureS.getName() << endl;
	//cout << _figureS.getWidth() << endl;
	//cout << _figureS.getHeight() << endl;

	//cout << _figureI << endl;
	//cout << _figureT << endl;
	//cout << _figureL << endl;
	//cout << _figureS << endl;

	
	//cout << _figureT << endl;

	//for (int _i = 0; _i < 4; _i++) {

	//	for (const auto& _connection : _figureT.getConnections()) {
	//		cout << "X: " << _connection._x
	//			<< " Y: " << _connection._y
	//			<< " Direction: " << _connection._direction
	//			<< '\n';
	//	}

	//	_figureT.rotate();
	//	cout << '\n';
	//	cout << _figureT << endl;
	//}

	//CTetroCatalog _catalog;

	//int _totalConnections = 0;

	//for (const auto& _figure : _catalog.getFigures()) {
	//	cout << _figure << endl;

	//	cout << "Jungčių skaičius: "
	//		<< _figure.getConnections().size() << endl;

	//	_totalConnections +=
	//		static_cast<int>(_figure.getConnections().size());
	//}

	//cout << "Orientacijų skaičius: "
	//	<< _catalog.getFigures().size() << endl;

	//cout << "Bendras jungčių skaičius: "
	//	<< _totalConnections << endl;

	CMaze _maze(50, 5);

	cout << "Plotis: " << _maze.getWidth() << endl;
	cout << "Aukštis: " << _maze.getHeight() << endl;

	SPosition _start{ 0, 2 };
	SPosition _finish{ _maze.getWidth() - 1 , 3};

	_maze.setStart(_start);
	_maze.setFinish(_finish);

	//Error checker
	SPosition _error{ 0, 50 };

	_maze.setStart(_error);
	_maze.setCell(0, 50, false);
	_maze.setCell(5, 2, false);

	cout << _maze << endl;

		return 0;
}