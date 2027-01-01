#pragma once
#include <string>
#include <vector>
#include <stdexcept>

using namespace std;

class CMenu {
private:
	string _title;
	vector<string> _items;

	int _selectedIndex{ 0 };

public:
	CMenu(const string& _menuTitle,
		const vector<string>& _menuItems);

	void moveUp();
	void moveDown();

	const string& getTitle() const;
	const vector<string>& getItems() const;

	int getSelectedIndex() const;

};