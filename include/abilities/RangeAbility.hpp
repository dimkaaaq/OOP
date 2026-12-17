
#ifndef ABILITIES_RANGE_ABILITY_HPP
#define ABILITIES_RANGE_ABILITY_HPP

#include "IAbility.hpp"

class World;

class RangeAbility : public IAbility {
public:
	static constexpr int kEnergyCost = 20;
	static constexpr int kInitialDamage = 0;
	static constexpr int kDamageUpgrade = 10;
	static constexpr int kMaxRange = 3;
	static constexpr int kBurnDuration = 3;
	static constexpr int kBurnDamage = 5;

	explicit RangeAbility(World& world);

	bool Use(Robot& caster, int target_x, int target_y) override;

	AbilityType GetType() const override {
		return AbilityType::Range;
	}
	
	int GetEnergyCost() const override;
	void Upgrade() override { damage_ += kDamageUpgrade; level_++; }
	int GetLevel() const override { return level_; }

private:
	World& world_;
	int level_ = 1;
	int damage_ = kInitialDamage;
};

#endif
