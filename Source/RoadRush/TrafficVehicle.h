// Copyright Epic Games, Inc. All Rights Reserved.
// TrafficVehicle.h - AI-driven traffic vehicle (cars, trucks, obstacles)

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "TrafficVehicle.generated.h"

class UStaticMeshComponent;
class UHealthComponent;

/** Direction the traffic vehicle travels. */
UENUM(BlueprintType)
enum class ETrafficDirection : uint8
{
	WithTraffic    UMETA(DisplayName = "With Traffic"),    // Same direction as player
	AgainstTraffic UMETA(DisplayName = "Against Traffic")  // Oncoming
};

/**
 * ATrafficVehicle
 *
 * A simple AI traffic actor that drives along the road at a constant speed.
 * Spawned and managed by ARaceManager. Uses lane-centre waypoints rather than
 * full spline paths so it can be dropped into any level without additional setup.
 *
 * Blueprint Usage (BP_TrafficVehicle):
 *   1. Reparent BP_TrafficVehicle to ATrafficVehicle.
 *   2. Assign a Static Mesh (car or truck).
 *   3. Place in level or let ARaceManager spawn it.
 */
UCLASS()
class ROADRUSH_API ATrafficVehicle : public AActor
{
	GENERATED_BODY()

public:
	ATrafficVehicle();

	virtual void Tick(float DeltaTime) override;

	// ─── Config ──────────────────────────────────────────────────────────────

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "RoadRush|Components")
	UStaticMeshComponent* VehicleMesh = nullptr;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "RoadRush|Components")
	UHealthComponent* HealthComp = nullptr;

	/** Speed at which this vehicle travels (cm/s). */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RoadRush|Traffic")
	float DriveSpeed = 800.f;

	/** Lane index (0 = left-most lane). */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RoadRush|Traffic")
	int32 LaneIndex = 0;

	/** Width of each lane in cm. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RoadRush|Traffic")
	float LaneWidth = 400.f;

	/** Travelling direction. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RoadRush|Traffic")
	ETrafficDirection Direction = ETrafficDirection::WithTraffic;

	/** Distance ahead of the player to despawn this vehicle. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RoadRush|Traffic")
	float DespawnDistance = 5000.f;

	// ─── Blueprint events ────────────────────────────────────────────────────

	/** Called when this traffic vehicle is destroyed by combat. */
	UFUNCTION(BlueprintImplementableEvent, Category = "RoadRush|Traffic")
	void OnVehicleDestroyed();

protected:
	virtual void BeginPlay() override;

private:
	/** Centre-line X offset for this vehicle's lane. */
	float LaneCentreOffset = 0.f;

	/** Keep track of the player for despawn checks. */
	APawn* PlayerPawn = nullptr;

	UFUNCTION()
	void HandleDestroyed();
};
