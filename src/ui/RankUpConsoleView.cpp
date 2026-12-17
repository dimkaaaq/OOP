#include "ui/RankUpConsoleView.hpp"

int RankUpConsoleView::ShowRankUpMenu(
	const std::vector<std::string>& ability_names,
	const std::vector<int>& ability_levels
) {
	std::cout << "\n====| ПОВЫШЕНИЕ РАНГА! |====\n\n";
	std::cout << "0. Получить новую способность\n";

	for (size_t i = 0; i < ability_names.size(); ++i) {
		std::cout << i + 1 << ". Улучшить: " << ability_names[i] 
					<< " (Lvl " << ability_levels[i] << ")\n";
	}

	int choice;
	std::cout << "Ваш выбор: ";
	if (!(std::cin >> choice)) {
		std::cin.clear();
		std::cin.ignore(10000, '\n');
		return -1;
	}
	return choice;
}

int RankUpConsoleView::ShowNewAbilityMenu() {
	std::cout << "Выберите новую: 1-Heal, 2-Melee, 3-Range, 4-Teleport: ";
	int choice;
	if (!(std::cin >> choice)) {
		std::cin.clear();
		std::cin.ignore(10000, '\n');
		return -1;
	}
	return choice;
}

void RankUpConsoleView::ShowMessage(const std::string& msg) {
	std::cout << msg << "\n";
}   
