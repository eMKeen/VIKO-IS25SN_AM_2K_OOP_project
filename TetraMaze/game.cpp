#include <Windows.h>
#include "game.h"

//>-------------------Start Game------------------

EGameResult CGame::startGame() {

	EGameResult _result;

	do {
		_result = playGame();

	} while (_result == EGameResult::RESTART);

	return _result;
}

//>-------------------Play Game------------------

EGameResult CGame::playGame() {

	const int _globalX = 200;
	const int _globalY = 100;

	CMaze _maze(_globalX, _globalY);
	CMazeGenerator _generator(_maze, _catalog);

	if (!_generator.generate()) {
		return EGameResult::GENERATION_FAILED;
	}

	CPlayer _player(_maze);
	CCamera _camera(_player.getPosition());
	CRender _render(_maze, _player, _camera);
	CTimer _timer;

	CMenu _pauseMenu("Žaidimas sustabdytas", {
		"Tęsti",
		"Žaisti iš naujo",
		"Nutraukti Žaidimą"
		});

	int _lastSecond = 0;
	_render.draw();
	_timer.start();

	_render.drawInfo(_timer.getTime());

	while (true) {

		const EKey _key = _input.readKey();

		bool _moved = false;

		switch (_key) {
		case EKey::UP:
			_moved = _player.move(EDirection::UP);
			break;
		case EKey::RIGHT:
			_moved = _player.move(EDirection::RIGHT);
			break;
		case EKey::DOWN:
			_moved = _player.move(EDirection::DOWN);
			break;
		case EKey::LEFT:
			_moved = _player.move(EDirection::LEFT);
			break;
		case EKey::ESC: {

			_timer.pause();

			const int _selected = runMenu(_pauseMenu, _render.getSize());

			switch (_selected) {
			case 0:
				_render.draw();
				_timer.resume();
				break;
			case 1:
				_timer.stop();
				return EGameResult::RESTART;
			case 2:
				_timer.stop();
				return EGameResult::EXIT;

			}

			break;

		}

		default:
			break;

		}

		if (_moved) {

			if (_player.isFinished()) {
				_timer.stop();
			}

			_camera.update(_player.getPosition());
			_render.draw();

			if (_player.isFinished()) {
				_render.drawInfo(_timer.getTime());

				//Doto result <<---

				return EGameResult::FINISHED;
			}
		}

		const int _currentSecond = _timer.getElapsedTime();

		if (_moved || _currentSecond != _lastSecond) {

			_render.drawInfo(_timer.getTime());

			_lastSecond = _currentSecond;

		}

		Sleep(10);

	}
}

//>----------------------Run------------------------

void CGame::run() {

	const EGameResult _result = startGame();

	cout << endl << endl;

	switch (_result) {
	case EGameResult::FINISHED:
		cout << "Labirintas įveiktas!" << endl;
		break;
	case EGameResult::EXIT:
		cout << "Žaidimas nutrauktas." << endl;
		break;
	case EGameResult::TIMEOUT:
		cout << "Žaidimo laikas baigėsi." << endl;
		break;
	case EGameResult::GENERATION_FAILED:
		cout << "Nepavyko sugeneruoti labirinto." << endl;
		break;

	default:
		break;
	}
}

//>-------------------Menu control------------------

int CGame::runMenu(CMenu& _menu,
	const SSize& _area) {

	CMenuRender _menuRender(_menu);

	_menuRender.draw(_area);

	while (true) {
		const EKey _key = _input.readKey();

		switch (_key) {
		case EKey::UP:
			_menu.moveUp();
			break;
		case EKey::DOWN:
			_menu.moveDown();
			break;
		case EKey::ENTER:
			return _menu.getSelectedIndex();

		default:
			Sleep(10);
			continue;
		}

		_menuRender.draw(_area);
	}
}

