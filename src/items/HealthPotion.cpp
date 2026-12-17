#include "items/HealthPotion.hpp"
#include "core/Robot.hpp"

void HealthPotion::Use(Robot& target) {
	target.TakeHeal(kHealAmount);
}
