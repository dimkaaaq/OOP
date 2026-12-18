#include "levels/FileLevelGenerator.hpp"
#include "core/Field.hpp"
#include "core/Robot.hpp"
#include "statuses/BurnStatus.hpp"
#include "statuses/SlowStatus.hpp"
#include "statuses/ShieldStatus.hpp"
#include "statuses/OverloadStatus.hpp"
#include "statuses/LootStatus.hpp"
#include <fstream>
#include <stdexcept>

FileLevelGenerator::FileLevelGenerator(const std::string& base_path)
	: base_path_(base_path), current_level_(0), player_start_pos_{0, 0} {}

std::vector<std::string> FileLevelGenerator::ReadLevelGrid(const std::string& filename, const Field& field) const {
	std::ifstream file(filename);
	if (!file) throw std::runtime_error("Cannot open level file: " + filename + ".");
	std::vector<std::string> lines;
	std::string line;
	while (std::getline(file, line)) {
		if (!line.empty() && line.back() == '\r') line.pop_back();
		if (!line.empty()) lines.push_back(line);
	}
	if (lines.empty() || lines.size() > static_cast<size_t>(field.GetHeight())) throw std::runtime_error("Invalid level height: " + filename + ".");
	const size_t width = lines.front().size();
	if (width == 0 || width > static_cast<size_t>(field.GetWidth())) throw std::runtime_error("Invalid level width: " + filename + ".");
	for (const auto& row : lines) {
		if (row.size() != width) throw std::runtime_error("Level rows have different widths: " + filename + ".");
	}
	return lines;
}

void FileLevelGenerator::ValidateLevelSymbols(const std::vector<std::string>& lines,
	const std::string& filename, std::pair<int, int>& player_start,
	std::vector<std::pair<int, int>>& enemy_positions) const {
	const size_t width = lines.front().size();
	player_start = {-1, -1};
	enemy_positions.clear();
	for (size_t row = 0; row < lines.size(); ++row) {
		for (size_t col = 0; col < width; ++col) {
			const char symbol = lines[row][col];
			const int x = static_cast<int>(col);
			const int y = static_cast<int>(lines.size() - row - 1);
			switch (symbol) {
				case '.': case ' ': case '#': case '!': case '%': case 'S': case '?': case '$': break;
				case 'P':
					if (player_start.first != -1) throw std::runtime_error("Multiple player starts in " + filename + ".");
					player_start = {x, y};
					break;
				case 'E': enemy_positions.emplace_back(x, y); break;
				default: throw std::runtime_error("Unknown symbol in level file: " + filename + ".");
			}
		}
	}
	if (player_start.first < 0 || enemy_positions.empty()) {
		throw std::runtime_error("Level must contain a player and at least one enemy: " + filename + ".");
	}
}

void FileLevelGenerator::PopulateFieldAndEnemies(Field& field, std::vector<Robot*>& enemies,
	const std::vector<std::string>& lines,
	const std::vector<std::pair<int, int>>& enemy_positions) const {
	field.Reset();
	for (size_t row = 0; row < lines.size(); ++row) {
		for (size_t col = 0; col < lines[row].size(); ++col) {
			const int x = static_cast<int>(col);
			const int y = static_cast<int>(lines.size() - row - 1);
			switch (lines[row][col]) {
				case '#': field.SetObstacle(x, y); break;
				case '!': field.GetCellRef(x, y).AddStatus(std::make_shared<BurnStatus>(3, 5)); break;
				case '%': field.GetCellRef(x, y).AddStatus(std::make_shared<SlowStatus>(2)); break;
				case 'S': field.GetCellRef(x, y).AddStatus(std::make_shared<ShieldStatus>(10)); break;
				case '?': field.GetCellRef(x, y).AddStatus(std::make_shared<OverloadStatus>()); break;
				case '$': field.GetCellRef(x, y).AddStatus(std::make_shared<LootStatus>()); break;
				default: break;
			}
		}
	}
	enemies.reserve(enemy_positions.size());
	for (size_t index = 0; index < enemy_positions.size(); ++index) {
		enemies.push_back(new Robot(2, 30, 8, 100, 100, 2));
	}
}

void FileLevelGenerator::GenerateLevel(Field& field, std::vector<Robot*>& enemies) {
	if (!enemies.empty()) throw std::logic_error("Enemy storage must be cleared before generating a level.");
	const int next_level = current_level_ + 1;
	const std::string filename = base_path_ + std::to_string(next_level) + ".txt";
	const auto lines = ReadLevelGrid(filename, field);
	std::pair<int, int> player_start;
	std::vector<std::pair<int, int>> enemy_positions;
	ValidateLevelSymbols(lines, filename, player_start, enemy_positions);
	PopulateFieldAndEnemies(field, enemies, lines, enemy_positions);
	enemy_positions_ = std::move(enemy_positions);
	player_start_pos_ = player_start;
	current_level_ = next_level;
}

int FileLevelGenerator::GetCurrentLevelIndex() const { return current_level_; }

std::vector<std::pair<int, int>> FileLevelGenerator::GetEnemyPositions() const {
	return enemy_positions_;
}

std::pair<int, int> FileLevelGenerator::GetPlayerStartPosition() const { return player_start_pos_; }

void FileLevelGenerator::SetLevel(int level) {
	if (level < 0) throw std::out_of_range("Invalid saved level.");
	current_level_ = level;
	enemy_positions_.clear();
}
