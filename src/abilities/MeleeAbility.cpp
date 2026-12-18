
#include "MeleeAbility.hpp"
#include "core/Robot.hpp"
#include "core/World.hpp"
#include <cmath>

MeleeAbility::MeleeAbility(World& world) : world_(world) {}

bool MeleeAbility::Use(Robot& caster, int, int) {
	if (caster.GetEnergy() < GetEnergyCost()) {
		return false;
	}

	caster.SpendEnergy(GetEnergyCost());

	int cx = world_.GetX(&caster);
	int cy = world_.GetY(&caster);

	for (Robot* enemy : world_.GetEnemies()) {
		if (!enemy->IsAlive()) {
			continue;
		}

		int ex = world_.GetX(enemy);
		int ey = world_.GetY(enemy);

		if (std::abs(ex - cx) <= range_ && std::abs(ey - cy) <= range_) {
			enemy->TakeDamage(caster.GetDamage());
		}
	}

	return true;
}

int MeleeAbility::GetEnergyCost() const {
	return kEnergyCost;
}
