#include "meniu.h"

//>-------------------Menu------------------

CMenu::CMenu(const string& _meniuTitle, const vector<string>& _menuItems)
: _title(_meniuTitle), _items(_menuItems) {

	if (_items.empty()) {
		throw invalid_argument("Meniu negali būti tuščias!");
	}
}

const string& CMenu::getTitle() const {

	return _title;
}

const vector<string>& CMenu::getItems() const {

	return _items;
}

int CMenu::getSelectedIndex() const {

	return _selectedIndex;
}

void CMenu::moveUp() {

	const int _totalItems = static_cast<int>(_items.size());

	_selectedIndex = (_selectedIndex - 1 + _totalItems) % _totalItems;

}

void CMenu::moveDown() {

	const int _totalItems = static_cast<int>(_items.size());

	_selectedIndex = (_selectedIndex + 1) % _totalItems;

}