#ifndef LEVELS_ILEVEL_GENERATOR_HPP
#define LEVELS_ILEVEL_GENERATOR_HPP

#include <vector>
#include <utility>

class Robot;
class Field;

class ILevelGenerator {
public:
	virtual ~ILevelGenerator() = default;

	virtual void GenerateLevel(Field& field, std::vector<Robot*>& enemies) = 0;
	virtual int GetCurrentLevelIndex() const = 0;

	virtual std::vector<std::pair<int, int>> GetEnemyPositions() const = 0;
	virtual std::pair<int, int> GetPlayerStartPosition() const = 0;
	virtual void SetLevel(int level) = 0;
};

#endif
