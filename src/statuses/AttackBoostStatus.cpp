#include "statuses/AttackBoostStatus.hpp"
#include "core/Robot.hpp"

void AttackBoostStatus::Apply(Robot& target) {
	target.IncreaseDamage(kDamageAmount);

}

void AttackBoostStatus::OnTurnEnd(Robot& target) {
	duration_--;
	if (duration_ == 0) {
		target.DecreaseDamage(kDamageAmount);
	}
}
void AttackBoostStatus::OnRemove(Robot& target) {
	if (duration_ > 0) {
		target.DecreaseDamage(kDamageAmount);
		duration_ = 0;
	}
}
