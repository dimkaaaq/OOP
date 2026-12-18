#include "ui/Renderer.hpp"
#include <iostream>
#include "core/Field.hpp"
#include "core/Robot.hpp"
#include "core/Vision.hpp"
#include "core/World.hpp"
#include "core/Cell.hpp"
#include "statuses/IStatus.hpp"

std::string Renderer::GetItemDisplayName(ItemType type) {
	switch (type) {
		case ItemType::HealthPotion: return "Health Potion";
		case ItemType::EnergyPotion: return "Energy Potion";
		case ItemType::AttackPotion: return "Attack Potion";
	}
	return "Unknown";
}

std::string Renderer::CellSymbol(const Field& field, int x, int y) const {
	const Cell& cell = field.GetCell(x, y);
	for (const auto& status : cell.GetStatuses()) {
		switch (status->GetType()) {
			case StatusType::Shield: return "S ";
			case StatusType::Burn: return "! ";
			case StatusType::Slow: return "% ";
			case StatusType::Overload: return "? ";
			case StatusType::Loot: return "$ ";
			case StatusType::AttackBoost: return "? ";
		}
	}
	if (!field.CanMoveTo(x, y)) return "# ";
	const int passability = field.GetCellPassability(x, y);
	if (passability == 2) return "~ ";
	if (passability == 3) return "& ";
	return ". ";
}

std::string Renderer::GetCellColor(const std::string& symbol, ViewMode mode,
	bool is_wall, bool has_status, bool has_enemy, bool is_explored) const {
	if (mode == ViewMode::HighlightEnemies && has_enemy) return "\033[91m";
	if (mode == ViewMode::HighlightObstacles && is_wall && is_explored) return "\033[34m";
	if (mode == ViewMode::HighlightStatuses && has_status && is_explored) return "\033[35m";
	if (mode != ViewMode::Standard) return "";
	if (symbol == "P ") return "\033[32m";
	if (symbol == "E ") return "\033[31m";
	if (symbol == "# ") return "\033[90m";
	if (symbol == "! " || symbol == "S " || symbol == "% " || symbol == "? ") return "\033[33m";
	if (symbol == "$ ") return "\033[36m";
	return "";
}

void Renderer::RenderMapRow(const World& world, const Vision& vision, ViewMode mode, int y) const {
	const Field& field = world.GetField();
	const Robot& player = world.GetPlayer();
	const std::string reset = "\033[0m";
	std::cout << "|";
	for (int x = 0; x < field.GetWidth(); ++x) {
		const bool is_explored = vision.IsExplored(x, y);
		const bool is_wall = !field.CanMoveTo(x, y);
		const bool has_status = !field.GetCell(x, y).GetStatuses().empty();
		bool has_enemy = false;
		if (vision.IsVisible(x, y)) {
			for (const Robot* enemy : world.GetEnemies()) {
				if (enemy->IsAlive() && world.GetX(enemy) == x && world.GetY(enemy) == y) {
					has_enemy = true;
					break;
				}
			}
		}
		std::string symbol = "  ";
		if (is_explored) {
			if (vision.IsVisible(x, y) && world.GetX(&player) == x && world.GetY(&player) == y && player.IsAlive()) {
				symbol = "P ";
			} else if (vision.IsVisible(x, y) && has_enemy) {
				symbol = "E ";
			} else {
				symbol = CellSymbol(field, x, y);
			}
		}
		const std::string color = GetCellColor(symbol, mode, is_wall, has_status, has_enemy, is_explored);
		std::cout << color << symbol << reset;
	}
	std::cout << "|    ";
}

void Renderer::RenderSidePanel(const World& world, ViewMode mode, int row_index) const {
	const Robot& player = world.GetPlayer();
	if (row_index == 0) std::cout << "=== PLAYER STATS ===";
	else if (row_index == 1) std::cout << "Health:   " << player.GetHealth() << " / " << player.GetMaxHealth() << " HP";
	else if (row_index == 2) std::cout << "Damage:   " << player.GetDamage() << " DMG";
	else if (row_index == 3) std::cout << "Rank:     " << player.GetRank() << " LVL";
	else if (row_index == 4) std::cout << "Exp:      " << player.GetExp() << " / " << player.GetRequiredExp();
	else if (row_index == 5) std::cout << "Energy:   " << player.GetEnergy() << " / " << player.GetMaxEnergy();
	else if (row_index == 6) {
		std::cout << "Statuses: ";
		bool has_status = false;
		if (player.HasStatus(StatusType::Burn)) { std::cout << "ГОРЕНИЕ "; has_status = true; }
		if (player.HasStatus(StatusType::Slow)) { std::cout << "ЗАМЕДЛЕНИЕ "; has_status = true; }
		if (player.HasStatus(StatusType::Shield)) {
			std::cout << "ЩИТ " << player.GetShieldAmount() << " HP ";
			has_status = true;
		}
		if (player.HasStatus(StatusType::Overload)) { std::cout << "ПЕРЕГРУЗКА "; has_status = true; }
		if (!has_status) std::cout << "None";
	} else if (row_index == 7) std::cout << "Enemies left: " << world.GetEnemies().size();
	else if (row_index == 8) std::cout << "Default controls: WASD - move, 1-4 - abilities";
	else if (row_index == 9) {
		if (mode == ViewMode::HighlightEnemies) std::cout << "Interface: Подсветка врагов, V - изменить";
		else if (mode == ViewMode::HighlightObstacles) std::cout << "Interface: Подсветка стен, V - изменить";
		else if (mode == ViewMode::HighlightStatuses) std::cout << "Interface: Подсветка Статусов, V - изменить";
		else if (mode == ViewMode::Standard) std::cout << "Interface: Стандартная подсветка, V - изменить";
		else std::cout << "Interface: Монохром, V - изменить";
	} else if (row_index == 10) std::cout << "----- INVENTORY -----";
	else if (row_index >= 11 && row_index < 11 + player.GetInventorySize()) {
		const int item_index = row_index - 11;
		std::cout << item_index + 1 << ". " << GetItemDisplayName(player.GetItemType(item_index));
	}
}

void Renderer::Render(const World& world, const Vision& vision, ViewMode mode, int current_level) {
	const Field& field = world.GetField();
	std::cout << "+";
	for (int x = 0; x < field.GetWidth(); ++x) std::cout << "--";
	std::cout << "+    LEVEL: " << current_level << "\n";
	for (int y = field.GetHeight() - 1; y >= 0; --y) {
		RenderMapRow(world, vision, mode, y);
		RenderSidePanel(world, mode, field.GetHeight() - 1 - y);
		std::cout << "\n";
	}
	std::cout << "+";
	for (int x = 0; x < field.GetWidth(); ++x) std::cout << "--";
	std::cout << "+\n\n";
}

void Renderer::RenderResult(bool player_won) {
	std::cout << (player_won ? "Victory!\n" : "Defeat!\n");
}

void Renderer::ClearScreen() {
	std::cout << "\033[2J\033[H";
}

void Renderer::ShowMessage(const std::string& message) {
	if (!message.empty()) std::cout << "\n" << message << "\n";
}
