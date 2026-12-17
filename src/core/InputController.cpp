#include "core/InputController.hpp"
#include <iostream>
#include <fstream>
#include <set>
#include <algorithm>
#include <cctype>

std::string InputController::Trim(const std::string& value) {
	const auto first = value.find_first_not_of(" \t\r\n");
	if (first == std::string::npos) return {};
	const auto last = value.find_last_not_of(" \t\r\n");
	return value.substr(first, last - first + 1);
}

InputController::InputController() {
	load_message_ = LoadControls("assets/controls.txt");
}

TurnCommand InputController::ReadTurnCommand() {
	TurnCommand command;
	command.type = GetCommand();
	if (command.type == Commands::Ability3 || command.type == Commands::Ability4) {
		if (!ReadOffset(command.target_dx, command.target_dy)) command.type = Commands::Invalid;
	} else if (command.type == Commands::Inventory) {
		int choice = 0;
		if (!ReadInteger("Введите номер предмета для использования: ", choice) || choice <= 0) {
			command.type = Commands::Invalid;
		} else {
			command.item_index = choice - 1;
		}
	}
	return command;
}

Commands InputController::GetCommand() {
	std::string token;
	if (!(std::cin >> token) || token.size() != 1) return Commands::Invalid;
	const char key = static_cast<char>(std::tolower(static_cast<unsigned char>(token[0])));
	const auto found = controls_.find(key);
	return found == controls_.end() ? Commands::Invalid : found->second;
}

bool InputController::ConfirmExit() {
	std::cout << "\nВы уверены, что хотите выйти в главное меню? (Да/Нет): ";
	std::string answer;
	if (!(std::cin >> answer)) return false;
	std::transform(answer.begin(), answer.end(), answer.begin(),
		[](unsigned char c) { return static_cast<char>(std::tolower(c)); });
	return answer == "да" || answer == "yes" || answer == "y" || answer == "д";
}

bool InputController::ReadInteger(const std::string& prompt, int& value) {
	std::cout << prompt;
	if (std::cin >> value) return true;
	std::cin.clear();
	std::cin.ignore(10000, '\n');
	return false;
}

bool InputController::ReadOffset(int& dx, int& dy) {
	std::cout << "Введите смещение (X Y): ";
	if (std::cin >> dx >> dy) return true;
	std::cin.clear();
	std::cin.ignore(10000, '\n');
	return false;
}

void InputController::SetDefaultControls() {
	controls_ = {
		{'w', Commands::Up}, {'s', Commands::Down}, {'a', Commands::Left}, {'d', Commands::Right},
		{'1', Commands::Ability1}, {'2', Commands::Ability2}, {'3', Commands::Ability3},
		{'4', Commands::Ability4}, {'v', Commands::ToggleView}, {'i', Commands::Inventory},
		{'q', Commands::ExitToMenu}, {'k', Commands::SaveGame}, {'l', Commands::LoadGame}
	};
}

Commands InputController::StringToCommand(const std::string& value) const {
	if (value == "Up") return Commands::Up;
	if (value == "Down") return Commands::Down;
	if (value == "Left") return Commands::Left;
	if (value == "Right") return Commands::Right;
	if (value == "Ability1") return Commands::Ability1;
	if (value == "Ability2") return Commands::Ability2;
	if (value == "Ability3") return Commands::Ability3;
	if (value == "Ability4") return Commands::Ability4;
	if (value == "ToggleView") return Commands::ToggleView;
	if (value == "Inventory") return Commands::Inventory;
	if (value == "ExitToMenu") return Commands::ExitToMenu;
	if (value == "SaveGame") return Commands::SaveGame;
	if (value == "LoadGame") return Commands::LoadGame;
	return Commands::Invalid;
}

std::string InputController::LoadControls(const std::string& filename) {
	std::ifstream file(filename);
	if (!file) {
		SetDefaultControls();
		return "Файл управления не найден. Используется стандартная раскладка.";
	}

	std::map<char, Commands> parsed;
	std::set<Commands> commands;
	std::string line;
	bool valid = true;

	while (std::getline(file, line)) {
		line = Trim(line);
		if (line.empty()) continue;
		const auto separator = line.find('=');
		if (separator == std::string::npos) {
			valid = false;
			break;
		}

		const std::string command_name = Trim(line.substr(0, separator));
		const std::string key_name = Trim(line.substr(separator + 1));
		if (key_name.size() != 1) {
			valid = false;
			break;
		}

		const char key = static_cast<char>(std::tolower(static_cast<unsigned char>(key_name[0])));
		const Commands command = StringToCommand(command_name);
		if (command == Commands::Invalid || parsed.count(key) || commands.count(command)) {
			valid = false;
			break;
		}
		parsed.emplace(key, command);
		commands.insert(command);
	}

	const std::set<Commands> required = {
		Commands::Up, Commands::Down, Commands::Left, Commands::Right,
		Commands::Ability1, Commands::Ability2, Commands::Ability3, Commands::Ability4,
		Commands::ToggleView, Commands::Inventory, Commands::ExitToMenu,
		Commands::SaveGame, Commands::LoadGame
	};

	if (!valid || commands != required || parsed.size() != required.size()) {
		SetDefaultControls();
		return "Ошибка конфигурации управления. Используется стандартная раскладка.";
	}

	controls_ = std::move(parsed);
	return "Конфигурация управления загружена.";
}
