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

	
	cout << _figureT << endl;

	for (int _i = 0; _i < 4; _i++) {

		for (const auto& _connection : _figureT.getConnections()) {
			cout << "X: " << _connection._x
				<< " Y: " << _connection._y
				<< " Direction: " << _connection._direction
				<< '\n';
		}

		_figureT.rotate();
		cout << '\n';
		cout << _figureT << endl;
	}

		return 0;
}