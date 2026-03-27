// Copyright Epic Games, Inc. All Rights Reserved.
// HealthComponent.h - Manages health, damage, and death for any actor

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "HealthComponent.generated.h"

// Delegate broadcast when health changes (NewHealth, MaxHealth)
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnHealthChanged, float, NewHealth, float, MaxHealth);

// Delegate broadcast when the owner dies
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnDeath);

/**
 * UHealthComponent
 *
 * Reusable component that handles health, damage intake, and death events.
 * Attach to any actor (BikePawn, EnemyBikePawn, TrafficVehicle, etc.) to give
 * it a health pool.
 *
 * Blueprint Usage:
 *   1. Add a HealthComponent to your actor Blueprint.
 *   2. Bind the OnHealthChanged and OnDeath events in the Event Graph.
 *   3. Call ApplyDamage() to reduce health; call Heal() to restore it.
 */
UCLASS(ClassGroup=(RoadRush), meta=(BlueprintSpawnableComponent))
class ROADRUSH_API UHealthComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UHealthComponent();

	// ─── Blueprint-Callable API ──────────────────────────────────────────────

	/** Apply damage to this component. Returns the actual damage dealt. */
	UFUNCTION(BlueprintCallable, Category = "RoadRush|Health")
	float ApplyDamage(float DamageAmount);

	/** Restore health by HealAmount. Clamped to MaxHealth. */
	UFUNCTION(BlueprintCallable, Category = "RoadRush|Health")
	void Heal(float HealAmount);

	/** Returns current health. */
	UFUNCTION(BlueprintPure, Category = "RoadRush|Health")
	float GetCurrentHealth() const { return CurrentHealth; }

	/** Returns maximum health. */
	UFUNCTION(BlueprintPure, Category = "RoadRush|Health")
	float GetMaxHealth() const { return MaxHealth; }

	/** Returns health as a 0-1 normalised fraction. */
	UFUNCTION(BlueprintPure, Category = "RoadRush|Health")
	float GetHealthPercent() const;

	/** Returns true if the owner is considered dead. */
	UFUNCTION(BlueprintPure, Category = "RoadRush|Health")
	bool IsDead() const { return bIsDead; }

	// ─── Events ──────────────────────────────────────────────────────────────

	/** Fires whenever health changes. */
	UPROPERTY(BlueprintAssignable, Category = "RoadRush|Health")
	FOnHealthChanged OnHealthChanged;

	/** Fires once when health reaches zero. */
	UPROPERTY(BlueprintAssignable, Category = "RoadRush|Health")
	FOnDeath OnDeath;

protected:
	virtual void BeginPlay() override;

	// ─── Config ──────────────────────────────────────────────────────────────

	/** Starting and maximum health for the owner. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RoadRush|Health", meta = (ClampMin = "1.0"))
	float MaxHealth = 100.f;

	/** If true, the component will respond to Unreal's built-in damage events. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RoadRush|Health")
	bool bAutoBindDamageEvents = true;

private:
	float CurrentHealth = 0.f;
	bool  bIsDead       = false;

	/** Called when the owning actor receives damage via TakeDamage(). */
	UFUNCTION()
	void HandleTakeAnyDamage(AActor* DamagedActor, float Damage, const UDamageType* DamageType,
	                         AController* InstigatedBy, AActor* DamageCauser);
};
