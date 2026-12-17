#include "core/Application.hpp"
#include <iostream>

#ifdef _WIN32
#include <windows.h>
#endif

int main() {
	std::ios_base::sync_with_stdio(false);
	std::cin.tie(nullptr);
	std::cout << std::unitbuf;
#ifdef _WIN32
	SetConsoleOutputCP(CP_UTF8);
	HANDLE console = GetStdHandle(STD_OUTPUT_HANDLE);
	DWORD console_mode = 0;
	if (GetConsoleMode(console, &console_mode)) {
		SetConsoleMode(console, console_mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
	}
#endif
	Application app;
	app.Run();
	return 0;
}
