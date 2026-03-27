// Copyright Epic Games, Inc. All Rights Reserved.
// CombatComponent.cpp

#include "CombatComponent.h"
#include "HealthComponent.h"
#include "GameFramework/Actor.h"
#include "GameFramework/Character.h"
#include "Kismet/GameplayStatics.h"
#include "DrawDebugHelpers.h"
#include "Engine/World.h"
#include "TimerManager.h"

UCombatComponent::UCombatComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

void UCombatComponent::BeginPlay()
{
	Super::BeginPlay();
}

// ─── Public API ─────────────────────────────────────────────────────────────

void UCombatComponent::PerformPunch(EAttackSide Side)
{
	PerformAttack(Side, EAttackType::Punch, PunchDamage, PunchReach);
}

void UCombatComponent::PerformKick(EAttackSide Side)
{
	PerformAttack(Side, EAttackType::Kick, KickDamage, KickReach);
}

// ─── Private ────────────────────────────────────────────────────────────────

void UCombatComponent::PerformAttack(EAttackSide Side, EAttackType AttackType, float Damage, float Reach)
{
	if (bIsAttacking)
	{
		return; // Still in cooldown
	}

	AActor* Owner = GetOwner();
	if (!Owner)
	{
		return;
	}

	bIsAttacking = true;

	// Build trace start/end from the owner's location with a lateral offset
	const FVector OwnerLocation  = Owner->GetActorLocation();
	const FVector OwnerRight     = Owner->GetActorRightVector();
	const float   SideMultiplier = (Side == EAttackSide::Right) ? 1.f : -1.f;

	// Offset the trace origin slightly to the side so we don't hit ourselves
	const FVector TraceStart = OwnerLocation + OwnerRight * (SideMultiplier * AttackLateralOffset);
	const FVector TraceEnd   = TraceStart    + OwnerRight * (SideMultiplier * Reach);

	// Sphere sweep to find overlapping actors
	FCollisionQueryParams QueryParams;
	QueryParams.AddIgnoredActor(Owner);
	QueryParams.bTraceComplex = false;

	TArray<FHitResult> HitResults;
	const bool bHit = GetWorld()->SweepMultiByChannel(
		HitResults,
		TraceStart,
		TraceEnd,
		FQuat::Identity,
		ECC_Pawn,
		FCollisionShape::MakeSphere(HitSphereRadius),
		QueryParams
	);

#if WITH_EDITOR
	// Draw debug sphere in editor/development builds
	DrawDebugSphere(GetWorld(), TraceEnd, HitSphereRadius, 8,
	                bHit ? FColor::Red : FColor::Green, false, 0.5f);
#endif

	if (bHit)
	{
		// Track actors we have already hit in this swing to avoid double-damage
		TSet<AActor*> AlreadyHit;

		for (const FHitResult& Hit : HitResults)
		{
			AActor* HitActor = Hit.GetActor();
			if (!HitActor || AlreadyHit.Contains(HitActor))
			{
				continue;
			}

			AlreadyHit.Add(HitActor);

			// Apply damage via Unreal's damage pipeline (respects HealthComponent binding)
			UGameplayStatics::ApplyDamage(HitActor, Damage, Owner->GetInstigatorController(),
			                              Owner, nullptr);

			// Apply knockback if the target has a primitive root component with physics
			if (UPrimitiveComponent* PrimComp = Cast<UPrimitiveComponent>(HitActor->GetRootComponent()))
			{
				if (PrimComp->IsSimulatingPhysics())
				{
					const FVector ImpulseDir = (HitActor->GetActorLocation() - OwnerLocation).GetSafeNormal();
					PrimComp->AddImpulse(ImpulseDir * KnockbackForce, NAME_None, true);
				}
			}

			UE_LOG(LogTemp, Verbose, TEXT("CombatComponent: %s hit %s for %.1f damage (%s)"),
			       *Owner->GetName(), *HitActor->GetName(), Damage,
			       (AttackType == EAttackType::Punch) ? TEXT("Punch") : TEXT("Kick"));

			OnAttackHit.Broadcast(HitActor, AttackType, Damage);
		}
	}

	// Start cooldown timer before allowing the next attack
	GetWorld()->GetTimerManager().SetTimer(
		AttackCooldownTimer,
		this,
		&UCombatComponent::ResetAttack,
		AttackCooldown,
		false
	);
}

void UCombatComponent::ResetAttack()
{
	bIsAttacking = false;
}
