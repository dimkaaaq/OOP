#ifndef CORE_ENTITY_CONTROLLER_HPP
#define CORE_ENTITY_CONTROLLER_HPP

#include <string>
#include <random>
#include "core/TurnCommand.hpp"
#include "abilities/IAbility.hpp"
#include "core/World.hpp"
#include "core/Vision.hpp"

class EntityController {
public:
	explicit EntityController(World& world);
	TurnResult PlayerTurn(const TurnCommand& command);
	void EnemyTurn();
	void RestoreEnergy();
	void UpdateVision();
	void ResetVision();
	void SetVisionMap(const Vision& vision);
	bool IsPlayerWin() const;
	bool IsGameOver() const;
	int GetVision() const;
	const Vision& GetVisionMap() const { return vision_; }
	const std::string& GetMessage() const { return message_; }
private:
	World& world_;
	Vision vision_;
	std::mt19937 rng_;
	std::string message_;
	static constexpr int kEnergyRestoreAmount = 10;
	static constexpr int kHealAmount = 20;
	enum class StepResult { Moved, Interacted };
	static AbilityType AbilityTypeForCommand(Commands command);
	static bool IsAbilityCommand(Commands command);
	static bool IsMovementCommand(Commands command);
	TurnResult HandleInventory(Robot& player, int item_index);
	TurnResult UseAbilityByCommand(Robot& player, const TurnCommand& command);
	Commands GetRandomDirection();
	bool GetDelta(Commands direction, int& dx, int& dy) const;
	bool CanStep(const Field& field, int x, int y, int steps_left, int& cost) const;
	StepResult ApplyStep(Robot& robot, int x, int y, int cost, int& steps_left);
	bool TryMove(Robot& robot, Commands direction);
};

#endif
