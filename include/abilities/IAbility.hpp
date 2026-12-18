
#ifndef ABILITIES_IABILITY_HPP
#define ABILITIES_IABILITY_HPP

#include <memory>

class Robot;

enum class AbilityType {
	Melee,
	Range,
	Teleport,
	Heal
};

class IAbility {
public:
	virtual ~IAbility() = default;

	virtual bool Use(Robot&) {
		return false;
	}

	virtual bool Use(Robot& caster, int, int) {
		return Use(caster);
	}

	virtual AbilityType GetType() const = 0;
	virtual int GetLevel() const = 0;
	virtual int GetEnergyCost() const = 0;
	virtual void Upgrade() = 0;
};

#endif
