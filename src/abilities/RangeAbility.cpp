
#include "RangeAbility.hpp"
#include "core/World.hpp"
#include "core/Robot.hpp"
#include "statuses/BurnStatus.hpp"
#include <cmath>
#include <memory>

RangeAbility::RangeAbility(World& world) : world_(world) {}

bool RangeAbility::Use(Robot& caster, int target_x, int target_y) {
	if (caster.GetEnergy() < GetEnergyCost()) {
		return false;
	}

	int cx = world_.GetX(&caster);
	int cy = world_.GetY(&caster);

	int dx = cx + target_x;
	int dy = cy + target_y;

	double dist = std::sqrt(std::pow(dx - cx, 2) + std::pow(dy - cy, 2));

	if (dist > kMaxRange) {
		return false;
	}

	Robot* target = world_.GetRobotAt(dx, dy);

	if (target == nullptr || target->GetTeam() == caster.GetTeam()) {
		return true;
	}

	caster.SpendEnergy(GetEnergyCost());
	target->TakeDamage(caster.GetDamage() + damage_);
	target->AddStatus(std::make_shared<BurnStatus>(kBurnDuration, kBurnDamage));

	return true;
}

int RangeAbility::GetEnergyCost() const {
	return kEnergyCost;
}
