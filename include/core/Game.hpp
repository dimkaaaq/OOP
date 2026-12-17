#ifndef CORE_GAME_HPP
#define CORE_GAME_HPP

#include <algorithm>
#include <random>
#include <stdexcept>
#include <string>
#include <vector>
#include "core/Field.hpp"
#include "core/Robot.hpp"
#include "core/World.hpp"
#include "core/EntityController.hpp"
#include "core/TurnCommand.hpp"
#include "core/ViewMode.hpp"
#include "abilities/AbilityFactory.hpp"

template <typename LevelGenerator, int LevelCount>
class Game {
	static_assert(LevelCount >= 0, "LevelCount cannot be negative");

public:
	Game(LevelGenerator& generator, int game_mode)
		: generator_(generator), game_mode_(game_mode), field_(30, 20),
		  player_(1, 40, 10, 100, 100, 2), world_(field_), controller_(world_) {}

	~Game() { DeleteEnemies(); }
	Game(const Game&) = delete;
	Game& operator=(const Game&) = delete;

	void Initialize() {
		if (!started_ && !is_loaded_) NextLevel();
		started_ = true;
		is_loaded_ = false;
	}

	TurnResult ProcessTurn(const TurnCommand& command) {
		return controller_.PlayerTurn(command);
	}

	void CompleteTurn() {
		controller_.EnemyTurn();
		controller_.RestoreEnergy();
		controller_.UpdateVision();
	}

	bool HasPendingRankUp() const { return player_.GetPendingRankUps() > 0; }

	bool ApplyRankUpChoice(int choice, int new_ability_type = 0) {
		if (!HasPendingRankUp()) return false;
		if (choice == 0) {
			if (player_.GetAbilityCount() >= 4) return false;
			auto ability = AbilityFactory::Create(new_ability_type, world_);
			if (!ability) return false;
			player_.AddAbility(std::move(ability));
		} else if (choice > 0 && choice <= player_.GetAbilityCount()) {
			player_.UpgradeAbility(choice - 1);
		} else {
			return false;
		}
		player_.DecreasePendingRankUps();
		return true;
	}

	bool AddInitialAbility(int ability_type) {
		if (player_.GetAbilityCount() != 0) return false;
		auto ability = AbilityFactory::Create(ability_type, world_);
		if (!ability) return false;
		player_.AddAbility(std::move(ability));
		return true;
	}

	bool IsPlayerAlive() const { return player_.IsAlive(); }
	bool HasPlayerWon() const { return controller_.IsPlayerWin(); }
	bool AdvanceLevel() {
		if (!HasNextLevel()) return false;
		NextLevel();
		return true;
	}

	void ToggleView() {
		const int next_mode = (static_cast<int>(current_view_mode_) + 1) % 4;
		current_view_mode_ = static_cast<ViewMode>(next_mode);
	}

	const Vision& GetVisionMap() const { return controller_.GetVisionMap(); }
	const std::string& GetMessage() const { return controller_.GetMessage(); }
	Robot& GetPlayer() { return player_; }
	const Robot& GetPlayer() const { return player_; }
	World& GetWorld() { return world_; }
	const World& GetWorld() const { return world_; }
	Field& GetField() { return field_; }
	const Field& GetField() const { return field_; }
	std::vector<Robot*>& GetEnemies() { return enemies_; }
	int GetCurrentLevelIndex() const { return generator_.GetCurrentLevelIndex(); }
	int GetGameMode() const { return game_mode_; }
	ViewMode GetViewMode() const { return current_view_mode_; }

	std::vector<std::string> GetPlayerAbilities() const {
		std::vector<std::string> abilities;
		for (int index = 0; index < player_.GetAbilityCount(); ++index) {
			abilities.push_back(AbilityTypeToString(player_.GetAbilityType(index)));
		}
		return abilities;
	}

	void SetLoaded(const Vision& vision) {
		started_ = true;
		is_loaded_ = true;
		controller_.SetVisionMap(vision);
		controller_.UpdateVision();
	}

private:
	static std::string AbilityTypeToString(AbilityType type) {
		switch (type) {
			case AbilityType::Heal: return "Heal";
			case AbilityType::Melee: return "Melee Strike";
			case AbilityType::Range: return "Range Attack";
			case AbilityType::Teleport: return "Teleportation";
		}
		return "Unknown";
	}

	bool HasNextLevel() const {
		if constexpr (LevelCount == 0) return true;
		return generator_.GetCurrentLevelIndex() < LevelCount;
	}

	void PlaceEnemies(const std::vector<std::pair<int, int>>& requested_positions) {
		std::vector<std::pair<int, int>> free_cells;
		free_cells.reserve(static_cast<size_t>(field_.GetWidth() * field_.GetHeight()));
		for (int y = 0; y < field_.GetHeight(); ++y) {
			for (int x = 0; x < field_.GetWidth(); ++x) {
				if (field_.CanMoveTo(x, y) && !world_.GetRobotAt(x, y)) free_cells.emplace_back(x, y);
			}
		}
		std::mt19937 rng(std::random_device{}());
		std::shuffle(free_cells.begin(), free_cells.end(), rng);
		size_t free_index = 0;
		for (size_t index = 0; index < enemies_.size(); ++index) {
			bool placed = false;
			if (index < requested_positions.size()) {
				const auto position = requested_positions[index];
				if (field_.CanMoveTo(position.first, position.second) &&
					!world_.GetRobotAt(position.first, position.second)) {
					world_.AddEnemy(*enemies_[index], position.first, position.second);
					placed = true;
				}
			}
			while (!placed && free_index < free_cells.size()) {
				const auto position = free_cells[free_index++];
				if (!world_.GetRobotAt(position.first, position.second)) {
					world_.AddEnemy(*enemies_[index], position.first, position.second);
					placed = true;
				}
			}
			if (!placed) throw std::runtime_error("Not enough free cells to place all enemies.");
		}
	}

	void GiveEnemyAbilities() {
		std::mt19937 rng(std::random_device{}());
		std::uniform_int_distribution<int> ability_choice(0, 1);
		for (Robot* enemy : enemies_) {
			const int type = ability_choice(rng) == 0 ? 1 : 4;
			auto ability = AbilityFactory::Create(type, world_);
			if (ability) enemy->AddAbility(std::move(ability));
		}
	}

	void NextLevel() {
		DeleteEnemies();
		player_.ClearStatuses();
		generator_.GenerateLevel(field_, enemies_);
		GiveEnemyAbilities();
		const auto start = generator_.GetPlayerStartPosition();
		if (!field_.IsValidPosition(start.first, start.second)) {
			throw std::runtime_error("Level generator returned an invalid player position.");
		}
		field_.RemoveObstacle(start.first, start.second);
		world_.AddPlayer(player_, start.first, start.second);
		PlaceEnemies(generator_.GetEnemyPositions());
		player_.SetCurrentEnergy(player_.GetMaxEnergy());
		controller_.ResetVision();
		controller_.UpdateVision();
	}

	void DeleteEnemies() {
		world_.ClearEnemies();
		for (Robot* enemy : enemies_) delete enemy;
		enemies_.clear();
	}

	LevelGenerator& generator_;
	int game_mode_;
	Field field_;
	Robot player_;
	ViewMode current_view_mode_ = ViewMode::Standard;
	std::vector<Robot*> enemies_;
	World world_;
	EntityController controller_;
	bool is_loaded_ = false;
	bool started_ = false;
};

#endif
