
#ifndef CORE_ROBOT_HPP
#define CORE_ROBOT_HPP

#include <vector>
#include <memory>
#include <algorithm>
#include <string>

#include "abilities/IAbility.hpp"
#include "statuses/IStatus.hpp"
#include "items/IItem.hpp"

class Robot {
public:
	Robot(int team, int max_health, int damage, int max_energy,
			int required_exp, int speed = 1);

	int GetTeam() const { return team_; }
	int GetDamage() const { return damage_; }
	int GetExp() const { return current_exp_; }
	int GetRequiredExp() const { return required_exp_; }
	int GetEnergy() const { return current_energy_; }
	int GetMaxEnergy() const { return max_energy_; }
	int GetHealth() const { return current_health_; }
	int GetMaxHealth() const { return max_health_; }
	int GetRank() const { return rank_; }
	int GetSpeed() const { return speed_; }
	int GetVision() const { return vision_; }

	bool IsAlive() const { return current_health_ > 0; }

	void TakeDamage(int value);
	void TakeHeal(int value);
	void RestoreEnergy(int value);
	void SpendEnergy(int value);
	void GainExp(int value);

	void IncreaseMaxHealth(int new_max_health);
	void IncreaseDamage(int value);
	void IncreaseSpeed(int value);
	void IncreaseVision(int value) {
		if (value > 0) vision_ = std::min(100, vision_ + value);
	}

	void SetRank(int value) { rank_ = value < 1 ? 1 : value; }
	void SetMaxHealth(int value) {
		if (value <= 0) return;
		max_health_ = value;
		if (current_health_ > value) current_health_ = value;
	}
	void SetCurrentHealth(int value) {
		current_health_ = value < 0 ? 0 : (value > max_health_ ? max_health_ : value);
	}
	void SetMaxEnergy(int value) {
		max_energy_ = value < 0 ? 0 : value;
		if (current_energy_ > max_energy_) current_energy_ = max_energy_;
	}
	void SetCurrentEnergy(int value) {
		current_energy_ = value < 0 ? 0 : (value > max_energy_ ? max_energy_ : value);
	}
	void SetCurrentExp(int value) { current_exp_ = value < 0 ? 0 : value; }
	void SetRequiredExp(int value) { required_exp_ = value <= 0 ? 1 : value; }
	void SetSpeed(int value) { speed_ = value <= 0 ? 1 : value; }
	void SetVision(int value) { vision_ = value < 0 ? 0 : (value > 100 ? 100 : value); }
	void SetPendingRankUps(int value) { pending_rank_ups_ = value < 0 ? 0 : value; }
	void SetDamage(int value) { damage_ = value < 0 ? 0 : value; }

	void Interact(Robot& target, int heal_value);

	void AddAbility(std::shared_ptr<IAbility> ability);
	bool UseAbility(int index, int target_x = -1, int target_y = -1);
	int GetAbilityCount() const { return static_cast<int>(abilities_.size()); }
	AbilityType GetAbilityType(int index) const;
	int GetAbilityLevel(int index) const;
	void ClearAbilities() { abilities_.clear(); }

	void AddStatus(std::shared_ptr<IStatus> status);
	void RestoreStatus(std::shared_ptr<IStatus> status);
	void RemoveStatus(StatusType type);
	void ProcessStatusesStart();
	void ProcessStatusesEnd();
	bool HasStatus(StatusType type) const;
	int GetShieldAmount() const;
	void TakeShieldDamage(int& damage);
	void ClearStatuses();

	int GetPendingRankUps() const { return pending_rank_ups_; }
	void DecreasePendingRankUps() {
		if (pending_rank_ups_ > 0) pending_rank_ups_--;
	}
	void UpgradeAbility(int index);
	int FindAbilityIndex(AbilityType type) const;

	void AddItem(std::shared_ptr<IItem> item);
	bool UseItem(int index);
	int GetInventorySize() const;
	ItemType GetItemType(int index) const;

	void DecreaseDamage(int value);

	void ClearInventory() { inventory_.clear(); }
	int GetStatusCount() const { return static_cast<int>(statuses_.size()); }

	std::shared_ptr<IStatus> GetStatus(int index) const {
		return index >= 0 && index < static_cast<int>(statuses_.size())
			? statuses_[index] : nullptr;
	}

	StatusType GetStatusType(int index) const {
		if (index >= 0 && index < static_cast<int>(statuses_.size())) {
			return statuses_[index]->GetType();
		}
		return StatusType::AttackBoost;
	}

private:
	void TryRankUp();

	int team_;
	int max_health_;
	int current_health_;
	int damage_;
	int max_energy_;
	int current_energy_;
	int current_exp_;
	int required_exp_;
	int rank_;
	int speed_ = 1;
	int vision_ = 5;

	int pending_rank_ups_ = 0;

	std::vector<std::shared_ptr<IAbility>> abilities_;
	std::vector<std::shared_ptr<IStatus>> statuses_;
	std::vector<std::shared_ptr<IItem>> inventory_;
};

#endif
