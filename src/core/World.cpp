#include "core/World.hpp"
#include "core/Field.hpp"
#include "core/Robot.hpp"
#include <stdexcept>
#include <algorithm>

World::World(Field& field) : field_(field) {}

void World::AddPlayer(Robot& player, int x, int y) {
	if (!field_.IsValidPosition(x, y) || !field_.CanMoveTo(x, y)) {
		throw std::invalid_argument("Invalid player spawn position.");
	}
	Robot* occupant = GetRobotAt(x, y);
	if (occupant && occupant != &player) {
		throw std::invalid_argument("Player spawn cell is occupied.");
	}
	if (player_ && player_ != &player) {
		throw std::invalid_argument("World already has a player.");
	}
	player_ = &player;
	positions_[&player] = {x, y};
}

void World::AddEnemy(Robot& enemy, int x, int y) {
	if (!field_.IsValidPosition(x, y) || !field_.CanMoveTo(x, y)) {
		throw std::invalid_argument("Invalid enemy spawn position.");
	}
	if (GetRobotAt(x, y)) throw std::invalid_argument("Enemy spawn cell is occupied.");
	if (std::find(enemies_.begin(), enemies_.end(), &enemy) != enemies_.end()) {
		throw std::invalid_argument("Enemy is already in this world.");
	}
	enemies_.push_back(&enemy);
	positions_[&enemy] = {x, y};
}

int World::GetX(const Robot* robot) const {
	const auto found = positions_.find(robot);
	return found == positions_.end() ? -1 : found->second.first;
}

int World::GetY(const Robot* robot) const {
	const auto found = positions_.find(robot);
	return found == positions_.end() ? -1 : found->second.second;
}

void World::MoveRobot(Robot* robot, int x, int y) {
	if (!robot || !field_.IsValidPosition(x, y) || !field_.CanMoveTo(x, y)) return;
	if (GetRobotAt(x, y) && GetRobotAt(x, y) != robot) return;
	const auto found = positions_.find(robot);
	if (found != positions_.end()) found->second = {x, y};
}

Robot* World::GetRobotAt(int x, int y) const {
	if (player_ && player_->IsAlive() && GetX(player_) == x && GetY(player_) == y) {
		return player_;
	}
	for (Robot* enemy : enemies_) {
		if (enemy && enemy->IsAlive() && GetX(enemy) == x && GetY(enemy) == y) return enemy;
	}
	return nullptr;
}

void World::ClearEnemies() {
	for (Robot* enemy : enemies_) positions_.erase(enemy);
	enemies_.clear();
}

void World::RemoveDeadEnemies() {
	enemies_.erase(
		std::remove_if(enemies_.begin(), enemies_.end(),
			[](Robot* enemy) { return !enemy || !enemy->IsAlive(); }),
		enemies_.end());
	for (auto it = positions_.begin(); it != positions_.end();) {
		if (!it->first || !it->first->IsAlive()) it = positions_.erase(it);
		else ++it;
	}
}
