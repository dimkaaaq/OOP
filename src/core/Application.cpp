#include "core/Application.hpp"
#include <algorithm>
#include <sstream>

Application::Application() = default;

void Application::WaitEnter() {
	std::cout << "\nНажмите Enter, чтобы вернуться в меню...";
	std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
	std::cin.get();
}

int Application::ReadSavedMode() const {
	std::ifstream file(kSaveFile);
	std::string line;
	while (std::getline(file, line)) {
		const std::string prefix = "GameMode:";
		if (line.rfind(prefix, 0) != 0) continue;
		try {
			size_t used = 0;
			const int mode = std::stoi(line.substr(prefix.size()), &used);
			return mode >= 1 && mode <= 3 ? mode : 0;
		} catch (...) {
			return 0;
		}
	}
	return 0;
}

void Application::DeleteEnemies(std::vector<Robot*>& enemies) const {
	for (Robot* enemy : enemies) delete enemy;
	enemies.clear();
}

bool Application::BuildAbilities(World& world, const std::vector<std::string>& entries,
	std::vector<std::shared_ptr<IAbility>>& result) const {
	result.clear();
	for (const auto& entry : entries) {
		const auto separator = entry.find_last_of(' ');
		if (separator == std::string::npos) return false;
		const std::string name = entry.substr(0, separator);
		int level = 0;
		try {
			size_t used = 0;
			level = std::stoi(entry.substr(separator + 1), &used);
			if (used != entry.size() - separator - 1 || level <= 0 || level > 100) return false;
		} catch (...) {
			return false;
		}
		auto ability = AbilityFactory::CreateByName(name, world);
		if (!ability) return false;
		for (int current = 1; current < level; ++current) ability->Upgrade();
		result.push_back(std::move(ability));
	}
	return result.size() <= 4;
}

template <typename Generator, int LevelCount>
bool Application::LoadInto(Game<Generator, LevelCount>& game, Generator& generator) {
	Robot staged_player = game.GetPlayer();
	Field staged_field(game.GetField().GetWidth(), game.GetField().GetHeight());
	World staged_world(staged_field);
	std::vector<Robot*> staged_enemies;
	std::vector<std::string> staged_abilities;
	std::vector<std::vector<std::string>> staged_enemy_abilities;
	int loaded_level = 0;
	int loaded_mode = 0;
	int player_x = 0;
	int player_y = 0;
	Vision staged_vision(staged_field.GetWidth(), staged_field.GetHeight());
	if (!save_manager_.Load(kSaveFile, loaded_level, loaded_mode, staged_player, staged_world,
		staged_field, staged_vision, staged_enemies, player_x, player_y, staged_abilities,
		staged_enemy_abilities)) {
		DeleteEnemies(staged_enemies);
		renderer_.ShowMessage("Файл сохранения повреждён. Текущая игра не изменена.");
		return false;
	}
	if (loaded_mode != game.GetGameMode() ||
		(LevelCount > 0 && (loaded_level < 1 || loaded_level > LevelCount))) {
		DeleteEnemies(staged_enemies);
		renderer_.ShowMessage("Сохранение не соответствует выбранному режиму.");
		return false;
	}
	std::vector<std::shared_ptr<IAbility>> abilities;
	if (!BuildAbilities(game.GetWorld(), staged_abilities, abilities)) {
		DeleteEnemies(staged_enemies);
		renderer_.ShowMessage("Сохранение содержит неизвестные способности.");
		return false;
	}
	std::vector<std::pair<int, int>> enemy_positions;
	enemy_positions.reserve(staged_enemies.size());
	for (Robot* enemy : staged_enemies) {
		const int x = staged_world.GetX(enemy);
		const int y = staged_world.GetY(enemy);
		if (x < 0 || y < 0) {
			DeleteEnemies(staged_enemies);
			renderer_.ShowMessage("Некорректное положение врага в сохранении.");
			return false;
		}
		enemy_positions.emplace_back(x, y);
	}
	game.GetWorld().ClearEnemies();
	for (Robot* enemy : game.GetEnemies()) delete enemy;
	game.GetEnemies().clear();
	game.GetField() = staged_field;
	game.GetPlayer() = staged_player;
	game.GetPlayer().ClearAbilities();
	for (auto& ability : abilities) game.GetPlayer().AddAbility(std::move(ability));
	game.GetWorld().AddPlayer(game.GetPlayer(), player_x, player_y);
	for (size_t index = 0; index < staged_enemies.size(); ++index) {
		Robot* enemy = staged_enemies[index];
		game.GetEnemies().push_back(enemy);
		game.GetWorld().AddEnemy(*enemy, enemy_positions[index].first, enemy_positions[index].second);
	}
	staged_enemies.clear();
	for (size_t enemy_index = 0; enemy_index < game.GetEnemies().size(); ++enemy_index) {
		for (const auto& entry : staged_enemy_abilities[enemy_index]) {
			const auto separator = entry.find_last_of(' ');
			const std::string ability_name = entry.substr(0, separator);
			const int ability_level = std::stoi(entry.substr(separator + 1));
			auto ability = AbilityFactory::CreateByName(ability_name, game.GetWorld());
			for (int level_index = 1; ability && level_index < ability_level; ++level_index) ability->Upgrade();
			if (ability) game.GetEnemies()[enemy_index]->AddAbility(std::move(ability));
		}
	}
	generator.SetLevel(loaded_level);
	game.SetLoaded(staged_vision);
	renderer_.ShowMessage("Сохранение загружено.");
	return true;
}

template <typename Generator, int LevelCount>
Application::TurnFlow Application::HandleTurnResult(Game<Generator, LevelCount>& game,
	Generator& generator, TurnResult result) {
	if (result == TurnResult::ExitRequested) return TurnFlow::EndGame;
	if (result == TurnResult::SaveRequested) {
		const bool saved = save_manager_.Save(kSaveFile, game.GetCurrentLevelIndex(),
			game.GetGameMode(), game.GetPlayer(), game.GetWorld(), game.GetPlayerAbilities(),
			game.GetVisionMap());
		renderer_.ShowMessage(saved ? "Игра успешно сохранена." : "Ошибка сохранения.");
		return TurnFlow::Continue;
	}
	if (result == TurnResult::LoadRequested) {
		LoadInto(game, generator);
		return TurnFlow::Continue;
	}
	if (result == TurnResult::ViewChanged) {
		game.ToggleView();
		return TurnFlow::Continue;
	}
	return result == TurnResult::NoAction ? TurnFlow::Continue : TurnFlow::FinishTurn;
}

template <typename Generator, int LevelCount>
void Application::HandleRankUps(Game<Generator, LevelCount>& game) {
	while (game.HasPendingRankUp()) {
		std::vector<std::string> names;
		std::vector<int> levels;
		for (int index = 0; index < game.GetPlayer().GetAbilityCount(); ++index) {
			const AbilityType type = game.GetPlayer().GetAbilityType(index);
			switch (type) {
				case AbilityType::Heal: names.push_back("Heal"); break;
				case AbilityType::Melee: names.push_back("Melee Strike"); break;
				case AbilityType::Range: names.push_back("Range Attack"); break;
				case AbilityType::Teleport: names.push_back("Teleportation"); break;
			}
			levels.push_back(game.GetPlayer().GetAbilityLevel(index));
		}
		const int choice = rank_up_view_.ShowRankUpMenu(names, levels);
		int new_type = 0;
		if (choice == 0) {
			if (game.GetPlayer().GetAbilityCount() >= 4) {
				rank_up_view_.ShowMessage("У вас уже есть все способности. Выберите улучшение.");
				continue;
			}
			new_type = rank_up_view_.ShowNewAbilityMenu();
		}
		if (!game.ApplyRankUpChoice(choice, new_type)) continue;
	}
}

template <typename Generator, int LevelCount>
bool Application::CompleteGameTurn(Game<Generator, LevelCount>& game) {
	game.CompleteTurn();
	if (!game.IsPlayerAlive()) {
		renderer_.ClearScreen();
		renderer_.RenderResult(false);
		return true;
	}
	if (game.HasPlayerWon() && !game.AdvanceLevel()) {
		renderer_.ClearScreen();
		renderer_.RenderResult(true);
		return true;
	}
	return false;
}

template <typename Generator, int LevelCount>
void Application::RunGame(Game<Generator, LevelCount>& game, Generator& generator, bool is_new_game) {
	try {
		if (is_new_game) {
			const int ability_type = rank_up_view_.ShowNewAbilityMenu();
			if (!game.AddInitialAbility(ability_type)) {
				renderer_.ShowMessage("Не удалось выбрать начальную способность.");
				return;
			}
		}
		game.Initialize();
		while (true) {
			renderer_.ClearScreen();
			renderer_.Render(game.GetWorld(), game.GetVisionMap(), game.GetViewMode(),
				game.GetCurrentLevelIndex());
			renderer_.ShowMessage(game.GetMessage());
			TurnCommand command = input_.ReadTurnCommand();
			if (command.type == Commands::ExitToMenu && !input_.ConfirmExit()) continue;
			const TurnFlow flow = HandleTurnResult(game, generator, game.ProcessTurn(command));
			if (flow == TurnFlow::EndGame) return;
			if (flow == TurnFlow::Continue) continue;
			HandleRankUps(game);
			if (CompleteGameTurn(game)) return;
		}
	} catch (const std::exception& error) {
		renderer_.ShowMessage(std::string("Ошибка игры: ") + error.what());
	}
}

template <typename Generator, int LevelCount>
void Application::StartNew(Generator& generator, int mode) {
	Game<Generator, LevelCount> game(generator, mode);
	RunGame(game, generator, true);
}

template <typename Generator, int LevelCount>
void Application::StartLoaded(Generator& generator, int mode) {
	Game<Generator, LevelCount> game(generator, mode);
	if (LoadInto(game, generator)) RunGame(game, generator, false);
}

void Application::Run() {
	bool show_controls_message = true;
	while (true) {
		const MenuChoice choice = menu_.ShowMainMenu();
		if (show_controls_message && !input_.GetLoadMessage().empty()) {
			renderer_.ShowMessage(input_.GetLoadMessage());
			show_controls_message = false;
		}
		if (choice == MenuChoice::Exit) break;
		if (choice == MenuChoice::Campaign) {
			FileLevelGenerator generator("assets/level");
			StartNew<FileLevelGenerator, 3>(generator, 1);
		} else if (choice == MenuChoice::RandomMode) {
			RandomLevelGenerator generator;
			StartNew<RandomLevelGenerator, 3>(generator, 2);
		} else if (choice == MenuChoice::EndlessGame) {
			EndlessLevelGenerator generator;
			StartNew<EndlessLevelGenerator, 0>(generator, 3);
		} else if (choice == MenuChoice::LoadGame) {
			const int mode = ReadSavedMode();
			if (mode == 1) {
				FileLevelGenerator generator("assets/level");
				StartLoaded<FileLevelGenerator, 3>(generator, 1);
			} else if (mode == 2) {
				RandomLevelGenerator generator;
				StartLoaded<RandomLevelGenerator, 3>(generator, 2);
			} else if (mode == 3) {
				EndlessLevelGenerator generator;
				StartLoaded<EndlessLevelGenerator, 0>(generator, 3);
			} else {
				renderer_.ShowMessage("Файл сохранения не найден или повреждён.");
			}
		} else {
			renderer_.ShowMessage("Неверный выбор.");
		}
		WaitEnter();
	}
}
