#include <iostream>
#include <Windows.h>
#include "main.h"

using namespace std;

int main() {
	SetConsoleOutputCP(CP_UTF8);
	SetConsoleCP(CP_UTF8);

	CTetrominoI _figureI;

	cout << _figureI.getName() << endl;
	cout << _figureI.getWidth() << endl;
	cout << _figureI.getHeight() << endl;

	CTetrominoT _figureT;

	cout << _figureT.getName() << endl;
	cout << _figureT.getWidth() << endl;
	cout << _figureT.getHeight() << endl;

	CTetrominoL _figureL;

	cout << _figureL.getName() << endl;
	cout << _figureL.getWidth() << endl;
	cout << _figureL.getHeight() << endl;

	CTetrominoS _figureS;

	cout << _figureS.getName() << endl;
	cout << _figureS.getWidth() << endl;
	cout << _figureS.getHeight() << endl;

	return 0;
}