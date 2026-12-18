#ifndef UI_IRANK_UP_VIEW_HPP
#define UI_IRANK_UP_VIEW_HPP

#include <vector>
#include <string>

class IRankUpView {
public:
	virtual ~IRankUpView() = default;
	
	virtual int ShowRankUpMenu(
		const std::vector<std::string>& ability_names,
		const std::vector<int>& ability_levels
	) = 0;
	
	virtual int ShowNewAbilityMenu() = 0;
	virtual void ShowMessage(const std::string& msg) = 0;
};

#endif
