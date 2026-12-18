#include "save/SaveManager.hpp"
#include "core/Robot.hpp"
#include "core/World.hpp"
#include "core/Field.hpp"
#include "core/Cell.hpp"
#include "core/Vision.hpp"
#include "abilities/AbilityFactory.hpp"
#include "items/AttackPotion.hpp"
#include "items/EnergyPotion.hpp"
#include "items/HealthPotion.hpp"
#include "statuses/AttackBoostStatus.hpp"
#include "statuses/BurnStatus.hpp"
#include "statuses/LootStatus.hpp"
#include "statuses/OverloadStatus.hpp"
#include "statuses/ShieldStatus.hpp"
#include "statuses/SlowStatus.hpp"
#include <fstream>
#include <sstream>
#include <tuple>
#include <memory>
#include <set>
#include <map>
#include <filesystem>

namespace {
struct StatusData {
	std::string name_;
	int first_ = 0;
	int second_ = 0;
};

struct SaveFormat {
	static std::string SerializeStatus(const std::shared_ptr<IStatus>& status);
	static std::string AbilityTypeToString(AbilityType type);
	static std::string ItemTypeToString(ItemType type);
	static std::shared_ptr<IStatus> CreateStatus(const StatusData& data);
	static bool ParseStatus(const std::string& value, StatusData& result);
	static std::shared_ptr<IItem> CreateItem(const std::string& name);
	static bool ParseInt(const std::string& value, int& output);
};

std::string SaveFormat::SerializeStatus(const std::shared_ptr<IStatus>& status) {
	if (!status) return {};

	switch (status->GetType()) {
		case StatusType::Burn: {
			auto value = std::dynamic_pointer_cast<BurnStatus>(status);
			if (!value) return {};
			return "Burn " + std::to_string(value->GetDuration()) + " " +
					std::to_string(value->GetDamage());
		}
		case StatusType::Shield: {
			auto value = std::dynamic_pointer_cast<ShieldStatus>(status);
			if (!value) return {};
			return "Shield " + std::to_string(value->GetAmount());
		}
		case StatusType::Slow: {
			auto value = std::dynamic_pointer_cast<SlowStatus>(status);
			if (!value) return {};
			return "Slow " + std::to_string(value->GetDuration());
		}
		case StatusType::AttackBoost: {
			auto value = std::dynamic_pointer_cast<AttackBoostStatus>(status);
			if (!value) return {};
			return "Attack_Boost " + std::to_string(value->GetDuration());
		}
		case StatusType::Overload:
			return "Overload";
		case StatusType::Loot:
			return "Loot";
	}

	return {};
}

std::string SaveFormat::AbilityTypeToString(AbilityType type) {
	switch (type) {
		case AbilityType::Heal: return "Heal";
		case AbilityType::Melee: return "Melee Strike";
		case AbilityType::Range: return "Range Attack";
		case AbilityType::Teleport: return "Teleportation";
	}
	return {};
}

std::string SaveFormat::ItemTypeToString(ItemType type) {
	switch (type) {
		case ItemType::HealthPotion: return "Health_Potion";
		case ItemType::EnergyPotion: return "Energy_Potion";
		case ItemType::AttackPotion: return "Attack_Potion";
	}
	return {};
}

std::shared_ptr<IStatus> SaveFormat::CreateStatus(const StatusData& data) {
	if (data.name_ == "Burn" && data.first_ > 0 && data.second_ >= 0)
		return std::make_shared<BurnStatus>(data.first_, data.second_);
	if (data.name_ == "Shield" && data.first_ > 0)
		return std::make_shared<ShieldStatus>(data.first_);
	if (data.name_ == "Slow" && data.first_ > 0)
		return std::make_shared<SlowStatus>(data.first_);
	if (data.name_ == "Attack_Boost" && data.first_ > 0)
		return std::make_shared<AttackBoostStatus>(data.first_);
	if (data.name_ == "Overload") return std::make_shared<OverloadStatus>();
	if (data.name_ == "Loot") return std::make_shared<LootStatus>();
	return nullptr;
}

bool SaveFormat::ParseStatus(const std::string& value, StatusData& result) {
	std::istringstream stream(value);
	if (!(stream >> result.name_)) return false;
	if (result.name_ == "Burn") {
		if (!(stream >> result.first_ >> result.second_)) {
			result.first_ = 3;
			result.second_ = 5;
		}
	} else if (result.name_ == "Shield") {
		if (!(stream >> result.first_)) result.first_ = 20;
	} else if (result.name_ == "Slow") {
		if (!(stream >> result.first_)) result.first_ = 3;
	} else if (result.name_ == "Attack_Boost") {
		if (!(stream >> result.first_)) result.first_ = 2;
	} else if (result.name_ != "Overload" && result.name_ != "Loot") {
		return false;
	}
	std::string extra;
	return !(stream >> extra);
}

std::shared_ptr<IItem> SaveFormat::CreateItem(const std::string& name) {
	if (name == "Attack_Potion") return std::make_shared<AttackPotion>();
	if (name == "Energy_Potion") return std::make_shared<EnergyPotion>();
	if (name == "Health_Potion") return std::make_shared<HealthPotion>();
	return nullptr;
}

bool SaveFormat::ParseInt(const std::string& value, int& output) {
	try {
		size_t used = 0;
		const int parsed = std::stoi(value, &used);
		if (used != value.size()) return false;
		output = parsed;
		return true;
	} catch (...) {
		return false;
	}
}

struct EnemyData {
	int x_ = 0;
	int y_ = 0;
	int team_ = 2;
	int max_hp_ = 0;
	int cur_hp_ = 0;
	int damage_ = 0;
	int max_energy_ = 0;
	int energy_ = 0;
	int exp_ = 0;
	int required_exp_ = 0;
	int rank_ = 1;
	int speed_ = 1;
	int vision_ = 5;
	int pending_rank_ups_ = 0;
};
}

bool SaveManager::WritePlayerState(std::ostream& file, const Robot& player,
	const std::vector<std::string>& player_abilities, int player_x, int player_y) const {
	file << "PlayerHP: " << player.GetHealth() << '\n';
	file << "PlayerMaxHP: " << player.GetMaxHealth() << '\n';
	file << "PlayerDamage: " << player.GetDamage() << '\n';
	file << "PlayerExp: " << player.GetExp() << '\n';
	file << "PlayerReqExp: " << player.GetRequiredExp() << '\n';
	file << "PlayerRank: " << player.GetRank() << '\n';
	file << "PlayerEnergy: " << player.GetEnergy() << '\n';
	file << "PlayerMaxEnergy: " << player.GetMaxEnergy() << '\n';
	file << "PlayerSpeed: " << player.GetSpeed() << '\n';
	file << "PlayerVision: " << player.GetVision() << '\n';
	file << "PlayerPendingRankUps: " << player.GetPendingRankUps() << '\n';
	file << "PlayerX: " << player_x << '\n';
	file << "PlayerY: " << player_y << '\n';
	file << "AbilityCount: " << player_abilities.size() << '\n';
	for (size_t index = 0; index < player_abilities.size(); ++index) {
		file << "Ability: " << player_abilities[index] << ' '
			<< player.GetAbilityLevel(static_cast<int>(index)) << '\n';
	}
	file << "InventoryCount: " << player.GetInventorySize() << '\n';
	for (int index = 0; index < player.GetInventorySize(); ++index) {
		const std::string item_name = SaveFormat::ItemTypeToString(player.GetItemType(index));
		if (item_name.empty()) return false;
		file << "Item: " << item_name << '\n';
	}
	file << "StatusCount: " << player.GetStatusCount() << '\n';
	for (int index = 0; index < player.GetStatusCount(); ++index) {
		const std::string status = SaveFormat::SerializeStatus(player.GetStatus(index));
		if (status.empty()) return false;
		file << "PlayerStatus: " << status << '\n';
	}
	return static_cast<bool>(file);
}

bool SaveManager::WriteFieldState(std::ostream& file, const Field& field, const Vision& vision) const {
	for (int y = 0; y < field.GetHeight(); ++y) {
		for (int x = 0; x < field.GetWidth(); ++x) {
			const Cell& cell = field.GetCell(x, y);
			file << "Passability: " << x << ' ' << y << ' ' << cell.GetPassability() << '\n';
			if (!cell.IsPassable()) file << "Wall: " << x << ' ' << y << '\n';
			for (const auto& status : cell.GetStatuses()) {
				const std::string value = SaveFormat::SerializeStatus(status);
				if (value.empty()) return false;
				file << "CellStatus: " << x << ' ' << y << ' ' << value << '\n';
			}
			file << "Explored: " << x << ' ' << y << ' ' << vision.IsExplored(x, y) << '\n';
		}
	}
	return static_cast<bool>(file);
}

bool SaveManager::WriteEnemyState(std::ostream& file, const World& world) const {
	int enemy_count = 0;
	for (Robot* enemy : world.GetEnemies()) if (enemy && enemy->IsAlive()) ++enemy_count;
	file << "EnemyCount: " << enemy_count << '\n';
	int saved_enemy_index = 0;
	for (Robot* enemy : world.GetEnemies()) {
		if (!enemy || !enemy->IsAlive()) continue;
		file << "Enemy: " << world.GetX(enemy) << ' ' << world.GetY(enemy) << ' '
			<< enemy->GetTeam() << ' ' << enemy->GetMaxHealth() << ' ' << enemy->GetHealth() << ' '
			<< enemy->GetDamage() << ' ' << enemy->GetMaxEnergy() << ' ' << enemy->GetEnergy() << ' '
			<< enemy->GetExp() << ' ' << enemy->GetRequiredExp() << ' ' << enemy->GetRank() << ' '
			<< enemy->GetSpeed() << ' ' << enemy->GetVision() << ' ' << enemy->GetPendingRankUps() << '\n';
		for (int ability_index = 0; ability_index < enemy->GetAbilityCount(); ++ability_index) {
			const std::string ability_name = SaveFormat::AbilityTypeToString(enemy->GetAbilityType(ability_index));
			if (ability_name.empty()) return false;
			file << "EnemyAbility: " << saved_enemy_index << ' ' << ability_name << ' '
				<< enemy->GetAbilityLevel(ability_index) << '\n';
		}
		++saved_enemy_index;
	}
	return static_cast<bool>(file);
}

bool SaveManager::Save(const std::string& filename, int level, int game_mode,
						const Robot& player, const World& world,
						const std::vector<std::string>& player_abilities, const Vision& vision) const {
	if (filename.empty() || level <= 0 || game_mode < 1 || game_mode > 3 ||
		player_abilities.size() != static_cast<size_t>(player.GetAbilityCount())) return false;
	for (size_t i = 0; i < player_abilities.size(); ++i) {
		if (player_abilities[i] != SaveFormat::AbilityTypeToString(player.GetAbilityType(static_cast<int>(i)))) return false;
	}
	const int player_x = world.GetX(&player);
	const int player_y = world.GetY(&player);
	if (!world.GetField().IsValidPosition(player_x, player_y)) return false;

	const std::string temporary_name = filename + ".tmp";
	std::error_code error;
	const auto parent = std::filesystem::path(filename).parent_path();
	if (!parent.empty()) std::filesystem::create_directories(parent, error);

	std::ofstream file(temporary_name, std::ios::trunc);
	if (!file) return false;

	auto fail_save = [&]() {
		file.close();
		std::filesystem::remove(temporary_name, error);
		return false;
	};

	file << "GameMode: " << game_mode << '\n';
	file << "Level: " << level << '\n';
	file << "FieldWidth: " << world.GetField().GetWidth() << '\n';
	file << "FieldHeight: " << world.GetField().GetHeight() << '\n';
	if (!WritePlayerState(file, player, player_abilities, player_x, player_y) ||
		!WriteFieldState(file, world.GetField(), vision) || !WriteEnemyState(file, world)) {
		return fail_save();
	}

	file.close();
	if (!file) {
		std::filesystem::remove(temporary_name, error);
		return false;
	}

	std::filesystem::rename(temporary_name, filename, error);
	if (error) {
		std::filesystem::remove(filename, error);
		error.clear();
		std::filesystem::rename(temporary_name, filename, error);
	}
	if (error) {
		std::filesystem::remove(temporary_name, error);
		return false;
	}
	return true;
}

struct SaveManager::LoadData {
	std::map<std::string, std::string> values_;
	std::vector<std::string> ability_entries_;
	std::vector<std::string> item_entries_;
	std::vector<std::string> player_status_entries_;
	std::vector<std::pair<int, int>> walls_;
	std::vector<std::tuple<int, int, int>> passabilities_;
	std::vector<std::tuple<int, int, std::string>> cell_statuses_;
	std::vector<EnemyData> enemy_entries_;
	std::vector<std::tuple<int, std::string, int>> enemy_ability_entries_;
	std::vector<std::tuple<int, int, bool>> explored_entries_;
	int mode_ = 0;
	int level_ = 0;
	int width_ = 0;
	int height_ = 0;
	int hp_ = 0;
	int max_hp_ = 0;
	int damage_ = 0;
	int exp_ = 0;
	int required_exp_ = 0;
	int rank_ = 0;
	int energy_ = 0;
	int max_energy_ = 0;
	int speed_ = 0;
	int player_vision_ = 0;
	int pending_rank_ups_ = 0;
	int player_x_ = 0;
	int player_y_ = 0;
	int ability_count_ = 0;
	int inventory_count_ = 0;
	int status_count_ = 0;
	int enemy_count_ = 0;
	std::vector<std::string> validated_abilities_;
	std::vector<std::shared_ptr<IItem>> staged_items_;
	std::vector<StatusData> staged_player_statuses_;
	std::unique_ptr<Field> staged_field_;
	std::unique_ptr<Vision> staged_vision_;
	std::unique_ptr<Robot> staged_player_;
	std::vector<std::unique_ptr<Robot>> staged_enemies_;
	std::vector<std::vector<std::string>> staged_enemy_abilities_;
};

bool SaveManager::ReadRawFile(const std::string& filename, LoadData& data) const {
	std::ifstream file(filename);
	if (!file) return false;
	const std::set<std::string> allowed_keys = {
		"GameMode", "Level", "FieldWidth", "FieldHeight", "PlayerHP", "PlayerMaxHP",
		"PlayerDamage", "PlayerExp", "PlayerReqExp", "PlayerRank", "PlayerEnergy",
		"PlayerMaxEnergy", "PlayerSpeed", "PlayerVision", "PlayerPendingRankUps",
		"PlayerX", "PlayerY", "AbilityCount", "InventoryCount", "StatusCount", "EnemyCount"
	};
	std::string line;
	while (std::getline(file, line)) {
		if (line.empty()) continue;
		const size_t separator = line.find(':');
		if (separator == std::string::npos) return false;
		const std::string key = line.substr(0, separator);
		std::string value = line.substr(separator + 1);
		const size_t first = value.find_first_not_of(" \t");
		value = first == std::string::npos ? std::string() : value.substr(first);
		if (key == "Ability") data.ability_entries_.push_back(value);
		else if (key == "Item") data.item_entries_.push_back(value);
		else if (key == "PlayerStatus") data.player_status_entries_.push_back(value);
		else if (key == "Wall") {
			std::istringstream stream(value);
			int x = 0, y = 0;
			std::string extra;
			if (!(stream >> x >> y) || (stream >> extra)) return false;
			data.walls_.emplace_back(x, y);
		} else if (key == "Passability") {
			std::istringstream stream(value);
			int x = 0, y = 0, passability = 0;
			std::string extra;
			if (!(stream >> x >> y >> passability) || (stream >> extra)) return false;
			data.passabilities_.emplace_back(x, y, passability);
		} else if (key == "CellStatus") {
			std::istringstream stream(value);
			int x = 0, y = 0;
			if (!(stream >> x >> y)) return false;
			std::string status_value;
			std::getline(stream >> std::ws, status_value);
			if (status_value.empty()) return false;
			data.cell_statuses_.emplace_back(x, y, status_value);
		} else if (key == "Explored") {
			std::istringstream stream(value);
			int x = 0, y = 0, explored = 0;
			std::string extra;
			if (!(stream >> x >> y >> explored) || (stream >> extra) ||
				(explored != 0 && explored != 1)) return false;
			data.explored_entries_.emplace_back(x, y, explored == 1);
		} else if (key == "Enemy") {
			std::istringstream stream(value);
			EnemyData enemy;
			std::string extra;
			if (!(stream >> enemy.x_ >> enemy.y_ >> enemy.team_ >> enemy.max_hp_ >> enemy.cur_hp_
				>> enemy.damage_ >> enemy.max_energy_ >> enemy.energy_ >> enemy.exp_
				>> enemy.required_exp_ >> enemy.rank_ >> enemy.speed_ >> enemy.vision_
				>> enemy.pending_rank_ups_) || (stream >> extra)) return false;
			data.enemy_entries_.push_back(enemy);
		} else if (key == "EnemyAbility") {
			std::istringstream stream(value);
			int enemy_index = 0, ability_level = 0;
			std::string ability_name, extra;
			if (!(stream >> enemy_index >> ability_name >> ability_level) || (stream >> extra)) return false;
			data.enemy_ability_entries_.emplace_back(enemy_index, ability_name, ability_level);
		} else {
			if (!allowed_keys.count(key) || data.values_.count(key)) return false;
			data.values_.emplace(key, value);
		}
	}
	return file.eof() && !file.bad();
}

bool SaveManager::ValidateHeaderAndCounts(LoadData& data, const Field& field) const {
	const std::vector<std::string> required_keys = {
		"GameMode", "Level", "PlayerHP", "PlayerMaxHP", "PlayerDamage", "PlayerExp",
		"PlayerReqExp", "PlayerRank", "PlayerEnergy", "PlayerMaxEnergy", "PlayerSpeed",
		"PlayerVision", "PlayerPendingRankUps", "PlayerX", "PlayerY", "AbilityCount",
		"InventoryCount", "StatusCount", "EnemyCount"
	};
	for (const auto& key : required_keys) if (!data.values_.count(key)) return false;
	auto read_number = [&](const std::string& key, int& output) {
		const auto found = data.values_.find(key);
		return found != data.values_.end() && SaveFormat::ParseInt(found->second, output);
	};
	data.width_ = field.GetWidth();
	data.height_ = field.GetHeight();
	
	if (!read_number("GameMode", data.mode_) || !read_number("Level", data.level_) ||
		(data.values_.count("FieldWidth") && !read_number("FieldWidth", data.width_)) ||
		(data.values_.count("FieldHeight") && !read_number("FieldHeight", data.height_)) ||
		!read_number("PlayerHP", data.hp_) || !read_number("PlayerMaxHP", data.max_hp_) ||
		!read_number("PlayerDamage", data.damage_) || !read_number("PlayerExp", data.exp_) ||
		!read_number("PlayerReqExp", data.required_exp_) || !read_number("PlayerRank", data.rank_) ||
		!read_number("PlayerEnergy", data.energy_) || !read_number("PlayerMaxEnergy", data.max_energy_) ||
		!read_number("PlayerSpeed", data.speed_) || !read_number("PlayerVision", data.player_vision_) ||
		!read_number("PlayerPendingRankUps", data.pending_rank_ups_) ||
		!read_number("PlayerX", data.player_x_) || !read_number("PlayerY", data.player_y_) ||
		!read_number("AbilityCount", data.ability_count_) ||
		!read_number("InventoryCount", data.inventory_count_) ||
		!read_number("StatusCount", data.status_count_) || !read_number("EnemyCount", data.enemy_count_)) return false;
	
		if (data.mode_ < 1 || data.mode_ > 3 || data.level_ <= 0 || data.width_ != field.GetWidth() ||
		data.height_ != field.GetHeight() || data.max_hp_ <= 0 || data.hp_ < 0 || data.hp_ > data.max_hp_ ||
		data.damage_ < 0 || data.exp_ < 0 || data.required_exp_ <= 0 || data.rank_ <= 0 ||
		data.max_energy_ < 0 || data.energy_ < 0 || data.energy_ > data.max_energy_ || data.speed_ <= 0 ||
		data.player_vision_ < 0 || data.pending_rank_ups_ < 0 || data.ability_count_ < 0 ||
		data.inventory_count_ < 0 || data.status_count_ < 0 || data.enemy_count_ < 0) return false;
	
		if (data.ability_entries_.size() != static_cast<size_t>(data.ability_count_) ||
		data.item_entries_.size() != static_cast<size_t>(data.inventory_count_) ||
		data.player_status_entries_.size() != static_cast<size_t>(data.status_count_) ||
		data.enemy_entries_.size() != static_cast<size_t>(data.enemy_count_)) return false;
	
		if (!data.explored_entries_.empty() &&
		data.explored_entries_.size() != static_cast<size_t>(data.width_ * data.height_)) return false;
	for (const auto& entry : data.ability_entries_) {
		const size_t separator = entry.find_last_of(' ');
		if (separator == std::string::npos) return false;
		const std::string name = entry.substr(0, separator);
		int ability_level = 0;
		if (!SaveFormat::ParseInt(entry.substr(separator + 1), ability_level) || ability_level <= 0 ||
			ability_level > 100 || (name != "Heal" && name != "Melee Strike" &&
			name != "Range Attack" && name != "Teleportation")) return false;
		data.validated_abilities_.push_back(name + " " + std::to_string(ability_level));
	}
	for (const auto& item : data.item_entries_) {
		auto created = SaveFormat::CreateItem(item);
		if (!created) return false;
		data.staged_items_.push_back(std::move(created));
	}
	for (const auto& entry : data.player_status_entries_) {
		StatusData status;
		if (!SaveFormat::ParseStatus(entry, status) || status.name_ == "Loot") return false;
		data.staged_player_statuses_.push_back(status);
	}
	return true;
}

bool SaveManager::ParseFieldState(LoadData& data) const {
	data.staged_field_ = std::make_unique<Field>(data.width_, data.height_);
	data.staged_field_->Reset();
	if (!data.staged_field_->IsValidPosition(data.player_x_, data.player_y_)) return false;
	for (const auto& entry : data.passabilities_) {
		const int x = std::get<0>(entry);
		const int y = std::get<1>(entry);
		const int passability = std::get<2>(entry);
		if (!data.staged_field_->IsValidPosition(x, y) || passability < 1 || passability > 3) return false;
		data.staged_field_->SetPassability(x, y, passability);
	}
	for (const auto& wall : data.walls_) {
		if (!data.staged_field_->IsValidPosition(wall.first, wall.second)) return false;
		data.staged_field_->SetObstacle(wall.first, wall.second);
	}
	for (const auto& entry : data.cell_statuses_) {
		const int x = std::get<0>(entry);
		const int y = std::get<1>(entry);
		StatusData status;
		if (!data.staged_field_->IsValidPosition(x, y) ||
			!SaveFormat::ParseStatus(std::get<2>(entry), status)) return false;
		auto created = SaveFormat::CreateStatus(status);
		if (!created) return false;
		data.staged_field_->GetCellRef(x, y).AddStatus(std::move(created));
	}
	if (!data.staged_field_->CanMoveTo(data.player_x_, data.player_y_)) return false;
	data.staged_vision_ = std::make_unique<Vision>(data.width_, data.height_);
	std::set<std::pair<int, int>> explored_positions;
	for (const auto& entry : data.explored_entries_) {
		const int x = std::get<0>(entry);
		const int y = std::get<1>(entry);
		if (!data.staged_field_->IsValidPosition(x, y) ||
			!explored_positions.emplace(x, y).second) return false;
		data.staged_vision_->SetExplored(x, y, std::get<2>(entry));
	}
	return true;
}

bool SaveManager::ParseEnemies(LoadData& data) const {
	std::set<std::pair<int, int>> occupied;
	occupied.emplace(data.player_x_, data.player_y_);
	data.staged_enemies_.reserve(data.enemy_entries_.size());
	for (const auto& entry : data.enemy_entries_) {
		if (!data.staged_field_->IsValidPosition(entry.x_, entry.y_) ||
			!data.staged_field_->CanMoveTo(entry.x_, entry.y_) ||
			!occupied.emplace(entry.x_, entry.y_).second || entry.team_ != 2 ||
			entry.max_hp_ <= 0 || entry.cur_hp_ <= 0 || entry.cur_hp_ > entry.max_hp_ ||
			entry.damage_ < 0 || entry.max_energy_ < 0 || entry.energy_ < 0 ||
			entry.energy_ > entry.max_energy_ || entry.exp_ < 0 || entry.required_exp_ <= 0 ||
			entry.rank_ <= 0 || entry.speed_ <= 0 || entry.vision_ < 0 || entry.pending_rank_ups_ < 0) return false;

		auto enemy = std::make_unique<Robot>(entry.team_, entry.max_hp_, entry.damage_,
			entry.max_energy_, entry.required_exp_, entry.speed_);

		enemy->SetCurrentHealth(entry.cur_hp_);
		enemy->SetCurrentEnergy(entry.energy_);
		enemy->SetCurrentExp(entry.exp_);
		enemy->SetRank(entry.rank_);
		enemy->SetVision(entry.vision_);
		enemy->SetPendingRankUps(entry.pending_rank_ups_);
		data.staged_enemies_.push_back(std::move(enemy));
	}
	data.staged_enemy_abilities_.resize(data.staged_enemies_.size());
	for (const auto& entry : data.enemy_ability_entries_) {
		const int enemy_index = std::get<0>(entry);
		const std::string& ability_name = std::get<1>(entry);
		const int ability_level = std::get<2>(entry);
		if (enemy_index < 0 || enemy_index >= static_cast<int>(data.staged_enemies_.size()) ||
			ability_level <= 0 || ability_level > 100 ||
			(ability_name != "Heal" && ability_name != "Teleportation")) return false;
		data.staged_enemy_abilities_[static_cast<size_t>(enemy_index)].push_back(
			ability_name + " " + std::to_string(ability_level));
	}
	return true;
}

bool SaveManager::BuildPlayer(LoadData& data) const {
	data.staged_player_ = std::make_unique<Robot>(1, data.max_hp_, data.damage_,
		data.max_energy_, data.required_exp_, data.speed_);
	data.staged_player_->SetCurrentHealth(data.hp_);
	data.staged_player_->SetCurrentEnergy(data.energy_);
	data.staged_player_->SetCurrentExp(data.exp_);
	data.staged_player_->SetRank(data.rank_);
	data.staged_player_->SetVision(data.player_vision_);
	data.staged_player_->SetPendingRankUps(data.pending_rank_ups_);
	for (const auto& status_data : data.staged_player_statuses_) {
		auto status = SaveFormat::CreateStatus(status_data);
		if (!status) return false;
		data.staged_player_->RestoreStatus(std::move(status));
	}
	for (auto& item : data.staged_items_) data.staged_player_->AddItem(std::move(item));
	return true;
}

bool SaveManager::CommitLoadedState(LoadData& data, Robot& player, World& world, Field& field,
	Vision& vision, std::vector<Robot*>& enemies, int& out_level, int& out_game_mode,
	int& out_player_x, int& out_player_y, std::vector<std::string>& out_abilities,
	std::vector<std::vector<std::string>>& out_enemy_abilities) const {
	World staged_world(*data.staged_field_);
	try {
		staged_world.AddPlayer(*data.staged_player_, data.player_x_, data.player_y_);
		for (size_t index = 0; index < data.staged_enemies_.size(); ++index) {
			const EnemyData& enemy = data.enemy_entries_[index];
			staged_world.AddEnemy(*data.staged_enemies_[index], enemy.x_, enemy.y_);
		}
	} catch (...) {
		return false;
	}
	world.ClearEnemies();
	for (Robot* old_enemy : enemies) delete old_enemy;
	enemies.clear();
	field = *data.staged_field_;
	player = *data.staged_player_;
	world.AddPlayer(player, data.player_x_, data.player_y_);
	for (size_t index = 0; index < data.staged_enemies_.size(); ++index) {
		Robot* enemy = data.staged_enemies_[index].release();
		enemies.push_back(enemy);
		const EnemyData& enemy_data = data.enemy_entries_[index];
		world.AddEnemy(*enemy, enemy_data.x_, enemy_data.y_);
	}
	vision = *data.staged_vision_;
	out_level = data.level_;
	out_game_mode = data.mode_;
	out_player_x = data.player_x_;
	out_player_y = data.player_y_;
	out_abilities = std::move(data.validated_abilities_);
	out_enemy_abilities = std::move(data.staged_enemy_abilities_);
	return true;
}

bool SaveManager::Load(const std::string& filename, int& out_level, int& out_game_mode,
	Robot& player, World& world, Field& field, Vision& vision,
	std::vector<Robot*>& enemies, int& out_player_x, int& out_player_y,
	std::vector<std::string>& out_abilities,
	std::vector<std::vector<std::string>>& out_enemy_abilities) const {
	LoadData data;
	return ReadRawFile(filename, data) && ValidateHeaderAndCounts(data, field) &&
		ParseFieldState(data) && ParseEnemies(data) && BuildPlayer(data) &&
		CommitLoadedState(data, player, world, field, vision, enemies, out_level,
			out_game_mode, out_player_x, out_player_y, out_abilities, out_enemy_abilities);
}
