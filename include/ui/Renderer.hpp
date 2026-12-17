#ifndef UI_RENDERER_HPP
#define UI_RENDERER_HPP

#include <string>
#include "core/ViewMode.hpp"
#include "items/IItem.hpp"

class World;
class Field;
class Vision;

class Renderer {
public:
	void Render(const World& world, const Vision& vision, ViewMode mode, int current_level);
	void RenderResult(bool player_won);
	void ShowMessage(const std::string& message);
	void ClearScreen();
	std::string CellSymbol(const Field& field, int x, int y) const;
private:
	static std::string GetItemDisplayName(ItemType type);
	std::string GetCellColor(const std::string& symbol, ViewMode mode,
		bool is_wall, bool has_status, bool has_enemy, bool is_explored) const;
	void RenderMapRow(const World& world, const Vision& vision, ViewMode mode, int y) const;
	void RenderSidePanel(const World& world, ViewMode mode, int row_index) const;
};

#endif
