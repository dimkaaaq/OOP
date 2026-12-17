#ifndef ABILITIES_HEAL_ABILITY_HPP
#define ABILITIES_HEAL_ABILITY_HPP

#include "IAbility.hpp"

class HealAbility : public IAbility {
public:
	static constexpr int kEnergyCost = 15;
	static constexpr int kHealAmount = 20;
	static constexpr int kHealUpgrade = 10;

	bool Use(Robot& caster) override;

	AbilityType GetType() const override {
		return AbilityType::Heal;
	}

	int GetEnergyCost() const override;
	void Upgrade() override { heal_amount_ += kHealUpgrade; level_++; }
	int GetLevel() const override { return level_; }

private:
	int level_ = 1;
	int heal_amount_ = kHealAmount;
};

#endif
