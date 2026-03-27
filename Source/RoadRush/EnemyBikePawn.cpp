// Copyright Epic Games, Inc. All Rights Reserved.
// EnemyBikePawn.cpp

#include "EnemyBikePawn.h"
#include "CombatComponent.h"
#include "AIController_Bike.h"

AEnemyBikePawn::AEnemyBikePawn()
{
	// Use the C++ AI controller by default; Blueprints can override
	AIControllerClass = AAIController_Bike::StaticClass();
	AutoPossessAI     = EAutoPossessAI::PlacedInWorldOrSpawned;
}

void AEnemyBikePawn::BeginPlay()
{
	Super::BeginPlay();
}

// ─── AI helpers ──────────────────────────────────────────────────────────────

bool AEnemyBikePawn::IsInAttackRange(AActor* Target) const
{
	if (!Target) return false;
	return FVector::Dist(GetActorLocation(), Target->GetActorLocation()) <= AttackRange;
}

void AEnemyBikePawn::AttackTarget(AActor* Target)
{
	if (!Target || !CombatComp) return;

	// Determine which side the target is on relative to this bike
	const FVector ToTarget = (Target->GetActorLocation() - GetActorLocation()).GetSafeNormal();
	const float   Dot      = FVector::DotProduct(GetActorRightVector(), ToTarget);

	const EAttackSide Side = (Dot >= 0.f) ? EAttackSide::Right : EAttackSide::Left;

	// Randomly choose punch or kick based on config
	if (FMath::FRand() < KickAttackChance)
	{
		CombatComp->PerformKick(Side);
	}
	else
	{
		CombatComp->PerformPunch(Side);
	}
}
