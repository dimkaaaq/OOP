#include "core/Field.hpp"
#include <random>
#include "statuses/BurnStatus.hpp"
#include "statuses/SlowStatus.hpp"
#include "statuses/ShieldStatus.hpp"
#include "statuses/OverloadStatus.hpp"
#include "statuses/LootStatus.hpp"

Field::Field(int width, int height) {
	width_ = width < kMinSize ? kMinSize : (width > kMaxSize ? kMaxSize : width);
	height_ = height < kMinSize ? kMinSize : (height > kMaxSize ? kMaxSize : height);
	grid_.assign(height_, std::vector<Cell>(width_));
}

bool Field::IsValidPosition(int x, int y) const {
	return x >= 0 && y >= 0 && x < width_ && y < height_;
}

void Field::SetObstacle(int x, int y) {
	if (IsValidPosition(x, y)) grid_[y][x].SetPassable(false);
}

void Field::RemoveObstacle(int x, int y) {
	if (IsValidPosition(x, y)) grid_[y][x].SetPassable(true);
}

bool Field::CanMoveTo(int x, int y) const {
	return IsValidPosition(x, y) && grid_[y][x].IsPassable();
}

int Field::GetCellPassability(int x, int y) const {
	return IsValidPosition(x, y) ? grid_[y][x].GetPassability() : 1;
}

void Field::SetPassability(int x, int y, int value) {
	if (IsValidPosition(x, y)) grid_[y][x].SetPassability(value);
}

const Cell& Field::GetCell(int x, int y) const {
	return grid_.at(y).at(x);
}

Cell& Field::GetCellRef(int x, int y) {
	return grid_.at(y).at(x);
}

void Field::Reset() {
	for (auto& row : grid_) {
		for (auto& cell : row) cell = Cell();
	}
}
void Field::Regenerate() {
	Reset();
	std::random_device rd;
	std::mt19937 gen(rd());
	std::uniform_int_distribution<> chance(0, 99);
	std::uniform_int_distribution<> status_type(0, 4);

	for (int y = 0; y < height_; ++y) {
		for (int x = 0; x < width_; ++x) {
			int roll = chance(gen);
			if (roll < 15) SetObstacle(x, y);
			else if (roll < 25) SetPassability(x, y, 2);
			else if (roll < 30) SetPassability(x, y, 3);
		}
	}

	RemoveObstacle(0, 0);
	SetPassability(0, 0, 1);

	for (int i = 0; i < width_ * height_ / 20; ++i) {
		int x = std::uniform_int_distribution<>(0, width_ - 1)(gen);
		int y = std::uniform_int_distribution<>(0, height_ - 1)(gen);
		if (!CanMoveTo(x, y) || (x == 0 && y == 0)) continue;
		switch (status_type(gen)) {
			case 0: GetCellRef(x, y).AddStatus(std::make_shared<BurnStatus>(3, 5)); break;
			case 1: GetCellRef(x, y).AddStatus(std::make_shared<SlowStatus>(2)); break;
			case 2: GetCellRef(x, y).AddStatus(std::make_shared<ShieldStatus>(10)); break;
			case 3: GetCellRef(x, y).AddStatus(std::make_shared<OverloadStatus>()); break;
			default: GetCellRef(x, y).AddStatus(std::make_shared<LootStatus>()); break;
		}
	}
}
