#include "levels/EndlessLevelGenerator.hpp"
#include "core/Field.hpp"
#include "core/Robot.hpp"
#include "statuses/ShieldStatus.hpp"
#include "statuses/BurnStatus.hpp"
#include "statuses/SlowStatus.hpp"

#include <algorithm>
#include <memory>
#include <random>
#include <stdexcept>

EndlessLevelGenerator::EndlessLevelGenerator() : current_level_(0) {}

void EndlessLevelGenerator::GenerateLevel(Field& field,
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

	std::mt19937 rng(std::random_device{}());
	int status_count = std::min(free_cells / 4, next_level * 2);

	for (int i = 0; i < status_count; ++i) {
		int x = std::uniform_int_distribution<int>(0, field.GetWidth() - 1)(rng);
		int y = std::uniform_int_distribution<int>(0, field.GetHeight() - 1)(rng);

		if (!field.CanMoveTo(x, y) || (x == 0 && y == 0)) {
			continue;
		}

		int status_type = std::uniform_int_distribution<int>(0, 2)(rng);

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

int EndlessLevelGenerator::GetCurrentLevelIndex() const {
	return current_level_;
}

std::vector<std::pair<int, int>> EndlessLevelGenerator::GetEnemyPositions() const {
	return {};
}

std::pair<int, int> EndlessLevelGenerator::GetPlayerStartPosition() const {
	return {0, 0};
}

void EndlessLevelGenerator::SetLevel(int level) {
	if (level < 0) {
		throw std::out_of_range("Invalid saved level.");
	}

	current_level_ = level;
}
