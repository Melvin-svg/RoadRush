// Copyright Epic Games, Inc. All Rights Reserved.
// AIController_Bike.cpp

#include "AIController_Bike.h"
#include "EnemyBikePawn.h"
#include "BikePawn.h"

#include "Engine/World.h"
#include "TimerManager.h"
#include "Kismet/GameplayStatics.h"

AAIController_Bike::AAIController_Bike()
{
	PrimaryActorTick.bCanEverTick = true;
}

void AAIController_Bike::BeginPlay()
{
	Super::BeginPlay();
}

void AAIController_Bike::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);

	ControlledBike = Cast<AEnemyBikePawn>(InPawn);

	FindPlayerBike();

	// Start the think loop
	if (GetWorld())
	{
		GetWorld()->GetTimerManager().SetTimer(
			ThinkTimer,
			this,
			&AAIController_Bike::ThinkTick,
			ThinkInterval,
			true /*looping*/
		);
	}
}

void AAIController_Bike::OnUnPossess()
{
	if (GetWorld())
	{
		GetWorld()->GetTimerManager().ClearTimer(ThinkTimer);
	}
	Super::OnUnPossess();
}

void AAIController_Bike::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	// Frame-by-frame movement is delegated back to the pawn's Tick via
	// ApplyMoveInput; the think loop only updates the target steer direction.
}

// ─── Think Loop ──────────────────────────────────────────────────────────────

void AAIController_Bike::ThinkTick()
{
	if (!ControlledBike) return;

	// Try to keep a reference to the player
	if (!PlayerBike)
	{
		FindPlayerBike();
	}

	// ── Obstacle avoidance ──────────────────────────────────────────────────
	float SteerValue = ComputeObstacleAvoidanceSteer();

	// ── Chase / lane-keep ───────────────────────────────────────────────────
	if (PlayerBike)
	{
		// Blend between chasing the player and straight-line racing
		const float AggroBlend  = ControlledBike->AggressionLevel;
		const float ChaseSteer  = ComputeSteerToward(PlayerBike->GetActorLocation());
		SteerValue               = FMath::Lerp(SteerValue, ChaseSteer, AggroBlend);

		// Attack if in range
		if (ControlledBike->IsInAttackRange(PlayerBike))
		{
			ControlledBike->AttackTarget(PlayerBike);
		}
	}

	// Apply the steering decision by manipulating the pawn's input directly.
	// We store the value on the pawn using a custom input property.
	// (Full Behavior Tree integration would use a Blackboard key here.)
	if (UPawnMovementComponent* MoveComp = ControlledBike->GetMovementComponent())
	{
		// We drive a minimal steering by adding a controller yaw input.
		// This is consumed by ABikePawn::UpdateMovement via GetInputAxisValue.
		ControlledBike->AddMovementInput(ControlledBike->GetActorForwardVector(), 1.f);
		AddYawInput(SteerValue * ControlledBike->TurnRate * ThinkInterval);
	}
}

// ─── Helpers ─────────────────────────────────────────────────────────────────

float AAIController_Bike::ComputeObstacleAvoidanceSteer() const
{
	if (!ControlledBike) return 0.f;

	const FVector Start     = ControlledBike->GetActorLocation();
	const FVector ForwardDir = ControlledBike->GetActorForwardVector();

	// Three parallel traces: centre, left offset, right offset
	const float   Offset     = 80.f;
	const FVector Right      = ControlledBike->GetActorRightVector();

	FCollisionQueryParams Params;
	Params.AddIgnoredActor(ControlledBike);

	bool bHitLeft   = GetWorld()->LineTraceTestByChannel(Start - Right * Offset, Start - Right * Offset + ForwardDir * ObstacleLookAhead, ObstacleChannel, Params);
	bool bHitCentre = GetWorld()->LineTraceTestByChannel(Start,                  Start + ForwardDir * ObstacleLookAhead,                    ObstacleChannel, Params);
	bool bHitRight  = GetWorld()->LineTraceTestByChannel(Start + Right * Offset, Start + Right * Offset + ForwardDir * ObstacleLookAhead, ObstacleChannel, Params);

	if (bHitRight && !bHitLeft)  return -1.f; // Steer left
	if (bHitLeft  && !bHitRight) return  1.f; // Steer right
	if (bHitCentre)
	{
		if (!bHitRight && bHitLeft) return 1.f;  // Dodge right if clear
		if (!bHitLeft && bHitRight) return -1.f; // Dodge left if clear
		// If both sides are blocked, maybe brake or take other evasive action.
		return FMath::RandBool() ? 1.f : -1.f; // Fallback to random dodge
	}
	return 0.f;
}

float AAIController_Bike::ComputeSteerToward(const FVector& TargetLocation) const
{
	if (!ControlledBike) return 0.f;

	const FVector ToTarget   = (TargetLocation - ControlledBike->GetActorLocation()).GetSafeNormal();
	const float   Dot        = FVector::DotProduct(ControlledBike->GetActorRightVector(), ToTarget);
	// Dot > 0 → target is to the right → steer right (+1)
	// Dot < 0 → target is to the left  → steer left  (-1)
	return FMath::Clamp(Dot * 2.f, -1.f, 1.f);
}

void AAIController_Bike::FindPlayerBike()
{
	AActor* PlayerActor = UGameplayStatics::GetPlayerPawn(GetWorld(), 0);
	PlayerBike          = Cast<ABikePawn>(PlayerActor);
}
