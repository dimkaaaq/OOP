
#ifndef ABILITIES_TELEPORT_ABILITY_HPP
#define ABILITIES_TELEPORT_ABILITY_HPP

#include "IAbility.hpp"

class World;

class TeleportAbility : public IAbility {
public:
	static constexpr int kInitialEnergyCost = 30;
	static constexpr int kEnergyCostReduction = 5;
	static constexpr int kMaxRange = 5;

	explicit TeleportAbility(World& world);

	bool Use(Robot& caster, int target_x, int target_y) override;

	AbilityType GetType() const override {
		return AbilityType::Teleport;
	}

	int GetEnergyCost() const override {
		return kInitialEnergyCost - energy_consumption_reduction_;
	}

	void Upgrade() override {
		energy_consumption_reduction_ += kEnergyCostReduction;
		level_++;
	}

	int GetLevel() const override { return level_; }

private:
	World& world_;
	int level_ = 1;
	int energy_consumption_reduction_ = 0;
};

#endif
