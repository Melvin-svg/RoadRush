// Copyright Epic Games, Inc. All Rights Reserved.
// CombatComponent.h - Handles melee attacks (punch / kick) while riding

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "CombatComponent.generated.h"

/** Which side the rider is attacking toward. */
UENUM(BlueprintType)
enum class EAttackSide : uint8
{
	Left  UMETA(DisplayName = "Left"),
	Right UMETA(DisplayName = "Right")
};

/** Type of melee attack. */
UENUM(BlueprintType)
enum class EAttackType : uint8
{
	Punch UMETA(DisplayName = "Punch"),
	Kick  UMETA(DisplayName = "Kick")
};

// Delegate fired when an attack lands on a target
DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FOnAttackHit, AActor*, HitActor, EAttackType, AttackType, float, DamageDealt);

/**
 * UCombatComponent
 *
 * Attach to BikePawn or EnemyBikePawn to provide melee combat while riding.
 * Uses a sphere trace from the rider's hand/foot socket position to detect
 * nearby actors and applies damage via Unreal's damage system.
 *
 * Blueprint Usage:
 *   1. Add CombatComponent to your pawn Blueprint.
 *   2. Call PerformPunch(Side) or PerformKick(Side) from the input event.
 *   3. Bind OnAttackHit to play hit reactions, sounds, or particles.
 */
UCLASS(ClassGroup=(RoadRush), meta=(BlueprintSpawnableComponent))
class ROADRUSH_API UCombatComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UCombatComponent();

	// ─── Blueprint-Callable API ──────────────────────────────────────────────

	/** Perform a punch attack to the specified side. */
	UFUNCTION(BlueprintCallable, Category = "RoadRush|Combat")
	void PerformPunch(EAttackSide Side);

	/** Perform a kick attack to the specified side. */
	UFUNCTION(BlueprintCallable, Category = "RoadRush|Combat")
	void PerformKick(EAttackSide Side);

	/** Returns true if the component is currently in attack cooldown. */
	UFUNCTION(BlueprintPure, Category = "RoadRush|Combat")
	bool IsAttacking() const { return bIsAttacking; }

	// ─── Events ──────────────────────────────────────────────────────────────

	/** Fired when a melee attack connects with a valid target. */
	UPROPERTY(BlueprintAssignable, Category = "RoadRush|Combat")
	FOnAttackHit OnAttackHit;

	// ─── Config ──────────────────────────────────────────────────────────────

	/** Lateral offset from the bike's center to start the attack trace (cm). */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RoadRush|Combat")
	float AttackLateralOffset = 60.f;

	/** Damage dealt by a punch. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RoadRush|Combat", meta = (ClampMin = "1.0"))
	float PunchDamage = 20.f;

	/** Damage dealt by a kick. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RoadRush|Combat", meta = (ClampMin = "1.0"))
	float KickDamage = 35.f;

	/** Reach of a punch trace (cm). */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RoadRush|Combat")
	float PunchReach = 120.f;

	/** Reach of a kick trace (cm). */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RoadRush|Combat")
	float KickReach = 100.f;

	/** Sphere radius used for hit detection. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RoadRush|Combat")
	float HitSphereRadius = 40.f;

	/** Minimum time between attacks (seconds). */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RoadRush|Combat", meta = (ClampMin = "0.1"))
	float AttackCooldown = 0.5f;

	/** Impulse force applied to hit targets (knockback). */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RoadRush|Combat")
	float KnockbackForce = 600.f;

protected:
	virtual void BeginPlay() override;

private:
	/** Core attack logic shared by punch and kick. */
	void PerformAttack(EAttackSide Side, EAttackType AttackType, float Damage, float Reach);

	/** Reset the attack flag after cooldown. */
	void ResetAttack();

	bool bIsAttacking = false;

	FTimerHandle AttackCooldownTimer;
};
