#ifndef CORE_INPUT_CONTROLLER_HPP
#define CORE_INPUT_CONTROLLER_HPP

#include <map>
#include <string>
#include "core/TurnCommand.hpp"

class InputController {
public:
	InputController();
	Commands GetCommand();
	TurnCommand ReadTurnCommand();
	bool ConfirmExit();
	bool ReadInteger(const std::string& prompt, int& value);
	bool ReadOffset(int& dx, int& dy);
	const std::string& GetLoadMessage() const { return load_message_; }
private:
	std::map<char, Commands> controls_;
	std::string load_message_;
	static std::string Trim(const std::string& value);
	std::string LoadControls(const std::string& filename);
	void SetDefaultControls();
	Commands StringToCommand(const std::string& value) const;
};

#endif
