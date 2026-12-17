#ifndef CORE_TURN_COMMAND_HPP
#define CORE_TURN_COMMAND_HPP

enum class Commands {
	Up, Down, Left, Right,
	Ability1, Ability2, Ability3, Ability4,
	ToggleView, Inventory, ExitToMenu, SaveGame, LoadGame, Invalid
};

enum class TurnResult {
	TurnTaken, NoAction, ViewChanged, ExitRequested, SaveRequested, LoadRequested
};

struct TurnCommand {
	Commands type = Commands::Invalid;
	int target_dx = 0;
	int target_dy = 0;
	int item_index = -1;
};

#endif
