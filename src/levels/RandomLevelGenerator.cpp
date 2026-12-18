#include "levels/RandomLevelGenerator.hpp"
#include "core/Field.hpp"
#include "core/Robot.hpp"
#include "statuses/ShieldStatus.hpp"
#include "statuses/BurnStatus.hpp"
#include "statuses/SlowStatus.hpp"

#include <algorithm>
#include <memory>
#include <stdexcept>

RandomLevelGenerator::RandomLevelGenerator() : current_level_(0) {}

void RandomLevelGenerator::GenerateLevel(Field& field,
											std::vector<Robot*>& enemies) {
	if (!enemies.empty()) {
		throw std::logic_error("Enemy storage must be cleared before generating a level.");
	}

	int next_level = current_level_ + 1;
	field.Regenerate();

	field.RemoveObstacle(0, 0);
	field.SetPassability(0, 0, 1);

	int free_cells = field.GetWidth() * field.GetHeight();
	int enemy_count = std::min(next_level + 2, free_cells / 2);

	int enemy_health = 30 + next_level * 15;
	int enemy_damage = 8 + next_level * 3;
	int enemy_rank = 5 + next_level;

	enemies.reserve(enemy_count);

	for (int i = 0; i < enemy_count; ++i) {
		Robot* enemy = new Robot(2, enemy_health, enemy_damage, 100, 100, 2);
		enemy->SetRank(enemy_rank);
		enemies.push_back(enemy);
	}

	int status_count = std::min(free_cells / 4, next_level * 2);

	for (int i = 0; i < status_count; ++i) {
		int x = std::uniform_int_distribution<int>(0, field.GetWidth() - 1)(rng_);
		int y = std::uniform_int_distribution<int>(0, field.GetHeight() - 1)(rng_);

		if (!field.CanMoveTo(x, y) || (x == 0 && y == 0)) {
			continue;
		}

		int status_type = std::uniform_int_distribution<int>(0, 2)(rng_);

		if (status_type == 0) {
			field.GetCellRef(x, y).AddStatus(std::make_shared<ShieldStatus>(20));
		} else if (status_type == 1) {
			field.GetCellRef(x, y).AddStatus(std::make_shared<BurnStatus>(3, 5));
		} else {
			field.GetCellRef(x, y).AddStatus(std::make_shared<SlowStatus>(3));
		}
	}

	current_level_ = next_level;
}

int RandomLevelGenerator::GetCurrentLevelIndex() const {
	return current_level_;
}

std::vector<std::pair<int, int>> RandomLevelGenerator::GetEnemyPositions() const {
	return {};
}

std::pair<int, int> RandomLevelGenerator::GetPlayerStartPosition() const {
	return {0, 0};
}

void RandomLevelGenerator::SetLevel(int level) {
	if (level < 0) {
		throw std::out_of_range("Invalid saved level.");
	}

	current_level_ = level;
}
