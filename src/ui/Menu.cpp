#include "ui/Menu.hpp"
#include <iostream>

MenuChoice Menu::ShowMainMenu() const {
	std::cout << "\033[2J\033[H";

	std::cout << "=========================\n";
	std::cout << "      SYMBOL WARS 3      \n";
	std::cout << "=========================\n";
	std::cout << "1. Кампания (из файлов)\n";
	std::cout << "2. Случайные уровни\n";
	std::cout << "3. Бесконечный режим\n";
	std::cout << "4. Загрузить игру\n";
	std::cout << "5. Выход\n";
	std::cout << "Ваш выбор: ";

	int choice;
	if (!(std::cin >> choice)) {
		std::cin.clear();
		std::cin.ignore(10000, '\n');
		return MenuChoice::Invalid;
	}
	
	switch(choice) {
		case 1: return MenuChoice::Campaign;
		case 2: return MenuChoice::RandomMode;
		case 3: return MenuChoice::EndlessGame;
		case 4: return MenuChoice::LoadGame;
		case 5: return MenuChoice::Exit;
		default: return MenuChoice::Invalid;
	}
}
