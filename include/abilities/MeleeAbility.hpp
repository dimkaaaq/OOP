#ifndef ABILITIES_MELEE_ABILITY_HPP
#define ABILITIES_MELEE_ABILITY_HPP

#include "IAbility.hpp"

class World;

class MeleeAbility : public IAbility {
public:
	static constexpr int kEnergyCost = 20;
	static constexpr int kInitialRange = 5;
	static constexpr int kRangeUpgrade = 2;

	explicit MeleeAbility(World& world);

	bool Use(Robot& caster, int target_x, int target_y) override;

	AbilityType GetType() const override {
		return AbilityType::Melee;
	}

	int GetEnergyCost() const override;
	void Upgrade() override { range_ += kRangeUpgrade; level_++; }
	int GetLevel() const override { return level_; }

private:
	World& world_;
	int level_ = 1;
	int range_ = kInitialRange;
};

#endif
