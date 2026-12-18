#ifndef SAVE_SAVE_MANAGER_HPP
#define SAVE_SAVE_MANAGER_HPP

#include <string>
#include <vector>
#include <iosfwd>
#include "core/Vision.hpp"

class Robot;
class World;
class Field;

class SaveManager {
public:
	bool Save(const std::string& filename, int level, int game_mode,
		const Robot& player, const World& world,
		const std::vector<std::string>& player_abilities, const Vision& vision) const;
	bool Load(const std::string& filename, int& out_level, int& out_game_mode,
		Robot& player, World& world, Field& field, Vision& vision,
		std::vector<Robot*>& enemies, int& out_player_x, int& out_player_y,
		std::vector<std::string>& out_abilities,
		std::vector<std::vector<std::string>>& out_enemy_abilities) const;
private:
	struct LoadData;
	bool ReadRawFile(const std::string& filename, LoadData& data) const;
	bool ValidateHeaderAndCounts(LoadData& data, const Field& field) const;
	bool ParseFieldState(LoadData& data) const;
	bool ParseEnemies(LoadData& data) const;
	bool BuildPlayer(LoadData& data) const;
	bool CommitLoadedState(LoadData& data, Robot& player, World& world, Field& field,
		Vision& vision, std::vector<Robot*>& enemies, int& out_level, int& out_game_mode,
		int& out_player_x, int& out_player_y, std::vector<std::string>& out_abilities,
		std::vector<std::vector<std::string>>& out_enemy_abilities) const;
	bool WritePlayerState(std::ostream& file, const Robot& player,
		const std::vector<std::string>& player_abilities, int player_x, int player_y) const;
	bool WriteFieldState(std::ostream& file, const Field& field, const Vision& vision) const;
	bool WriteEnemyState(std::ostream& file, const World& world) const;
};

#endif
