#ifndef UI_MENU_HPP
#define UI_MENU_HPP

enum class MenuChoice {
	Campaign,
	RandomMode,
	EndlessGame,
	LoadGame,
	Exit, 
	Invalid
};

class Menu {
public:
	MenuChoice ShowMainMenu() const;
};

#endif
