// Copyright Epic Games, Inc. All Rights Reserved.
// HealthComponent.cpp

#include "HealthComponent.h"
#include "GameFramework/Actor.h"

UHealthComponent::UHealthComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

void UHealthComponent::BeginPlay()
{
	Super::BeginPlay();

	// Initialise health to full
	CurrentHealth = MaxHealth;

	// Optionally bind to the owner's TakeDamage delegate so Blueprint damage
	// events automatically reduce health.
	if (bAutoBindDamageEvents)
	{
		AActor* Owner = GetOwner();
		if (Owner)
		{
			Owner->OnTakeAnyDamage.AddDynamic(this, &UHealthComponent::HandleTakeAnyDamage);
		}
	}
}

// ─── Public API ─────────────────────────────────────────────────────────────

float UHealthComponent::ApplyDamage(float DamageAmount)
{
	if (bIsDead || DamageAmount <= 0.f)
	{
		return 0.f;
	}

	const float ActualDamage = FMath::Min(DamageAmount, CurrentHealth);
	CurrentHealth             = FMath::Clamp(CurrentHealth - DamageAmount, 0.f, MaxHealth);

	UE_LOG(LogTemp, Verbose, TEXT("HealthComponent: %s took %.1f damage. Health: %.1f / %.1f"),
	       *GetOwner()->GetName(), DamageAmount, CurrentHealth, MaxHealth);

	OnHealthChanged.Broadcast(CurrentHealth, MaxHealth);

	if (CurrentHealth <= 0.f)
	{
		bIsDead = true;
		UE_LOG(LogTemp, Warning, TEXT("HealthComponent: %s has died."), *GetOwner()->GetName());
		OnDeath.Broadcast();
	}

	return ActualDamage;
}

void UHealthComponent::Heal(float HealAmount)
{
	if (bIsDead || HealAmount <= 0.f)
	{
		return;
	}

	CurrentHealth = FMath::Clamp(CurrentHealth + HealAmount, 0.f, MaxHealth);
	OnHealthChanged.Broadcast(CurrentHealth, MaxHealth);
}

float UHealthComponent::GetHealthPercent() const
{
	if (MaxHealth <= 0.f)
	{
		return 0.f;
	}
	return CurrentHealth / MaxHealth;
}

// ─── Private ────────────────────────────────────────────────────────────────

void UHealthComponent::HandleTakeAnyDamage(AActor* /*DamagedActor*/, float Damage,
                                           const UDamageType* /*DamageType*/,
                                           AController* /*InstigatedBy*/,
                                           AActor* /*DamageCauser*/)
{
	ApplyDamage(Damage);
}
