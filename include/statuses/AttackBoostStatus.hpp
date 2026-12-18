
#ifndef STATUSES_ATTACK_BOOST_STATUS_HPP
#define STATUSES_ATTACK_BOOST_STATUS_HPP

#include "statuses/IStatus.hpp"

class AttackBoostStatus : public IStatus {
public:
	constexpr static int kDamageAmount = 15;
	
	AttackBoostStatus(int duration) : duration_(duration) {}

	void Apply(Robot& target) override;
	void OnTurnStart(Robot&) override {}
	void OnTurnEnd(Robot& target) override;
	void OnRemove(Robot& target) override;
	bool IsExpired() const override { return duration_ <= 0; }
	StatusType GetType() const override { return StatusType::AttackBoost; }
	int GetDuration() const { return duration_; }
	int AbsorbDamage(int damage) override { return damage; }
	std::shared_ptr<IStatus> Clone() const override {
		return std::make_shared<AttackBoostStatus>(duration_);
	}

private:
	int duration_;
};

#endif
