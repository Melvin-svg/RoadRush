// Copyright Epic Games, Inc. All Rights Reserved.
// AIController_Bike.h - AI controller for enemy motorcycle racers

#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "AIController_Bike.generated.h"

class AEnemyBikePawn;
class ABikePawn;

/**
 * AAIController_Bike
 *
 * Controls AEnemyBikePawn. Runs a simple steering + attack loop on a timer
 * rather than a full Behavior Tree so that the gameplay logic is easy to follow
 * in code. A full Behavior Tree can be added later (see ROADMAP.md).
 *
 * Responsibilities:
 *   - Follow a spline or drive in a lane using SetFocalPoint / MoveToLocation
 *   - Avoid traffic vehicles using simple raycasts
 *   - Attack the player pawn when within AggressionLevel-gated range
 */
UCLASS()
class ROADRUSH_API AAIController_Bike : public AAIController
{
	GENERATED_BODY()

public:
	AAIController_Bike();

protected:
	virtual void BeginPlay()  override;
	virtual void Tick(float DeltaTime) override;

	virtual void OnPossess(APawn* InPawn)   override;
	virtual void OnUnPossess()              override;

	// ─── Config ──────────────────────────────────────────────────────────────

	/** How often (seconds) the AI re-evaluates its target and attack decision. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RoadRush|AI")
	float ThinkInterval = 0.25f;

	/** Collision channel used for obstacle avoidance traces. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RoadRush|AI")
	TEnumAsByte<ECollisionChannel> ObstacleChannel = ECC_WorldDynamic;

	/** Look-ahead distance for obstacle avoidance (cm). */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RoadRush|AI")
	float ObstacleLookAhead = 300.f;

private:
	AEnemyBikePawn* ControlledBike  = nullptr;
	ABikePawn*      PlayerBike      = nullptr;

	FTimerHandle ThinkTimer;

	/** Main AI decision loop, called every ThinkInterval seconds. */
	void ThinkTick();

	/** Steer away from obstacles detected by a forward raycast. */
	float ComputeObstacleAvoidanceSteer() const;

	/** Return steer value (-1..1) needed to move toward TargetLocation. */
	float ComputeSteerToward(const FVector& TargetLocation) const;

	/** Find the player bike in the world. */
	void FindPlayerBike();
};
