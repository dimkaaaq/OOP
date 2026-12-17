#include "items/EnergyPotion.hpp"
#include "core/Robot.hpp"

void EnergyPotion::Use(Robot& target) {
	target.RestoreEnergy(kEnergyAmount);
}
