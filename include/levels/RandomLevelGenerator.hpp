#ifndef LEVELS_RANDOM_LEVEL_GENERATOR_HPP
#define LEVELS_RANDOM_LEVEL_GENERATOR_HPP

#include "ILevelGenerator.hpp"
#include <random>

class RandomLevelGenerator : public ILevelGenerator {
public:
	RandomLevelGenerator();
	void GenerateLevel(Field& field, std::vector<Robot*>& enemies) override;
	int GetCurrentLevelIndex() const override;
	std::vector<std::pair<int, int>> GetEnemyPositions() const override;
	std::pair<int, int> GetPlayerStartPosition() const override;
	void SetLevel(int level) override;
private:
	int current_level_;
	std::mt19937 rng_{std::random_device{}()};
};

#endif
