#ifndef LEVELS_FILE_LEVEL_GENERATOR_HPP
#define LEVELS_FILE_LEVEL_GENERATOR_HPP

#include "levels/ILevelGenerator.hpp"
#include <string>
#include <vector>

class FileLevelGenerator : public ILevelGenerator {
public:
	explicit FileLevelGenerator(const std::string& base_path);
	void GenerateLevel(Field& field, std::vector<Robot*>& enemies) override;
	int GetCurrentLevelIndex() const override;
	std::vector<std::pair<int, int>> GetEnemyPositions() const override;
	std::pair<int, int> GetPlayerStartPosition() const override;
	void SetLevel(int level) override;
private:
	std::string base_path_;
	int current_level_;
	std::vector<std::pair<int, int>> enemy_positions_;
	std::pair<int, int> player_start_pos_;
	std::vector<std::string> ReadLevelGrid(const std::string& filename, const Field& field) const;
	void ValidateLevelSymbols(const std::vector<std::string>& lines, const std::string& filename,
		std::pair<int, int>& player_start,
		std::vector<std::pair<int, int>>& enemy_positions) const;
	void PopulateFieldAndEnemies(Field& field, std::vector<Robot*>& enemies,
		const std::vector<std::string>& lines,
		const std::vector<std::pair<int, int>>& enemy_positions) const;
};

#endif
