#include <iostream>
#include <Windows.h>
#include "main.h"

using namespace std;

int main() {
	SetConsoleOutputCP(CP_UTF8);
	SetConsoleCP(CP_UTF8);

	//CTetrominoI _figureI;
	//CTetrominoT _figureT;
	//CTetrominoL _figureL;
	//CTetrominoS _figureS;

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


	CMaze _maze(50, 20);
	CTetroCatalog _catalog;
	CMazeGenerator _generator(_maze, _catalog);

	_maze.setStart({ 0, 2 });

	SConnection _current{
		0,
		2,
		EDirection::RIGHT
	};

	const auto _direction =	_generator.getOppositeDirection(_current._direction);
	const auto& _candidates = _catalog.getCandidates(_direction);

	for (const auto& _candidate : _candidates) {
		const auto& _figure = _catalog.getFigures()[_candidate._figureIndex];
		const auto& _entry = _figure.getConnections()[_candidate._connectionIndex];

		SPosition _position{ -1, -1 };

		if (_generator.canPlaceFigure(
			_figure,
			_current,
			_entry,
			_position)) {

			_generator.placeFigure(_figure, _position);

			cout << _figure << endl;
			cout << _maze << endl;

			break;
		}
	}


	//CTetroCatalog _catalog;

	//cout << "Figures: "
	//	<< _catalog.getFigures().size() << endl;

	//cout << "UP: "
	//	<< _catalog.getCandidates(EDirection::UP).size() << endl;

	//cout << "RIGHT: "
	//	<< _catalog.getCandidates(EDirection::RIGHT).size() << endl;

	//cout << "DOWN: "
	//	<< _catalog.getCandidates(EDirection::DOWN).size() << endl;

	//cout << "LEFT: "
	//	<< _catalog.getCandidates(EDirection::LEFT).size() << endl;




		return 0;
}