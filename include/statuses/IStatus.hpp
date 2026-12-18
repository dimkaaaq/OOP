
#ifndef STATUSES_ISTATUS_HPP
#define STATUSES_ISTATUS_HPP

#include <memory>

class Robot;

enum class StatusType {
	AttackBoost,
	Burn,
	Loot,
	Overload,
	Shield,
	Slow
};

class IStatus {
public:
	virtual ~IStatus() = default;

	virtual void Apply(Robot&) = 0;
	virtual void OnTurnStart(Robot&) = 0;
	virtual void OnTurnEnd(Robot&) = 0;
	virtual void OnRemove(Robot&) {}
	virtual bool IsExpired() const = 0;
	virtual StatusType GetType() const = 0;
	virtual std::shared_ptr<IStatus> Clone() const = 0;
	virtual int AbsorbDamage(int damage) = 0;
};

#endif
