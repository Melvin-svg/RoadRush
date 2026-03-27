// Copyright Epic Games, Inc. All Rights Reserved.
// EnemyBikePawn.h - AI-controlled enemy motorcycle racer

#pragma once

#include "CoreMinimal.h"
#include "BikePawn.h"
#include "EnemyBikePawn.generated.h"

/**
 * AEnemyBikePawn
 *
 * Subclass of ABikePawn for AI-controlled opponents. Exposes additional
 * properties used by AIController_Bike to decide when to attack.
 *
 * Blueprint Usage (BP_EnemyBikePawn):
 *   1. Reparent BP_EnemyBikePawn to AEnemyBikePawn.
 *   2. Set the AIControllerClass to BP_AIController_Bike (or the C++ class).
 *   3. Assign a mesh and tune aggression / attack range sliders.
 */
UCLASS()
class ROADRUSH_API AEnemyBikePawn : public ABikePawn
{
	GENERATED_BODY()

public:
	AEnemyBikePawn();

	// ─── AI Config ───────────────────────────────────────────────────────────

	/** Probability (0-1) that the AI will choose to kick instead of punch when attacking. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RoadRush|AI", meta = (ClampMin = "0.0", ClampMax = "1.0"))
	float KickAttackChance = 0.5f;

	/** Distance at which the enemy will start a melee attack. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RoadRush|AI")
	float AttackRange = 200.f;

	/** How aggressive the enemy is (0 = passive, 1 = always attacking). */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RoadRush|AI",
	          meta = (ClampMin = "0.0", ClampMax = "1.0"))
	float AggressionLevel = 0.5f;

	/** Preferred racing lane index (used by the AI controller for lane-keeping). */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RoadRush|AI")
	int32 PreferredLane = 1;

	// ─── Blueprint-Callable helpers ──────────────────────────────────────────

	/** Called by the AI controller to trigger an attack on the player. */
	UFUNCTION(BlueprintCallable, Category = "RoadRush|AI")
	void AttackTarget(AActor* Target);

	/** Returns true when close enough to attack the given target. */
	UFUNCTION(BlueprintPure, Category = "RoadRush|AI")
	bool IsInAttackRange(AActor* Target) const;

protected:
	virtual void BeginPlay() override;
};
