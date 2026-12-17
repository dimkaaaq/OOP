#ifndef CORE_APPLICATION_HPP
#define CORE_APPLICATION_HPP

#include <iostream>
#include <fstream>
#include <limits>
#include <memory>
#include <string>
#include <utility>
#include <vector>
#include "core/Game.hpp"
#include "core/InputController.hpp"
#include "ui/Menu.hpp"
#include "ui/Renderer.hpp"
#include "ui/RankUpConsoleView.hpp"
#include "save/SaveManager.hpp"
#include "levels/FileLevelGenerator.hpp"
#include "levels/RandomLevelGenerator.hpp"
#include "levels/EndlessLevelGenerator.hpp"

class Application {
public:
	Application();
	void Run();
private:
	static constexpr const char* kSaveFile = "assets/save.txt";
	Menu menu_;
	InputController input_;
	Renderer renderer_;
	RankUpConsoleView rank_up_view_;
	SaveManager save_manager_;

	enum class TurnFlow { Continue, FinishTurn, EndGame };
	void WaitEnter();
	int ReadSavedMode() const;
	template <typename Generator, int LevelCount>
	TurnFlow HandleTurnResult(Game<Generator, LevelCount>& game, Generator& generator, TurnResult result);
	template <typename Generator, int LevelCount>
	void HandleRankUps(Game<Generator, LevelCount>& game);
	template <typename Generator, int LevelCount>
	bool CompleteGameTurn(Game<Generator, LevelCount>& game);
	void DeleteEnemies(std::vector<Robot*>& enemies) const;
	bool BuildAbilities(World& world, const std::vector<std::string>& entries,
		std::vector<std::shared_ptr<IAbility>>& result) const;
	template <typename Generator, int LevelCount>
	bool LoadInto(Game<Generator, LevelCount>& game, Generator& generator);
	template <typename Generator, int LevelCount>
	void RunGame(Game<Generator, LevelCount>& game, Generator& generator, bool is_new_game);
	template <typename Generator, int LevelCount>
	void StartNew(Generator& generator, int mode);
	template <typename Generator, int LevelCount>
	void StartLoaded(Generator& generator, int mode);
};

#endif
