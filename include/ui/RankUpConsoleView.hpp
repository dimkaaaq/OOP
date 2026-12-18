#ifndef UI_RANK_UP_CONSOLE_VIEW_HPP
#define UI_RANK_UP_CONSOLE_VIEW_HPP

#include "ui/IRankUpView.hpp"
#include <iostream>

class RankUpConsoleView : public IRankUpView {
public:
	int ShowRankUpMenu(
		const std::vector<std::string>& ability_names,
		const std::vector<int>& ability_levels
	) override;
	
	int ShowNewAbilityMenu() override;
	void ShowMessage(const std::string& msg) override;
};

#endif
