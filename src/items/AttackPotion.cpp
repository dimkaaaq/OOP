#include "items/AttackPotion.hpp"
#include "core/Robot.hpp"
#include "statuses/AttackBoostStatus.hpp"
#include <memory>

void AttackPotion::Use(Robot& target) {
	target.AddStatus(std::make_shared<AttackBoostStatus>(kDuration));
}
