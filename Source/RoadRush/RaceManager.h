// Copyright Epic Games, Inc. All Rights Reserved.
// RaceManager.h - Manages race state, traffic spawning, and position tracking

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "RaceManager.generated.h"

class ATrafficVehicle;
class AEnemyBikePawn;
class ABikePawn;

/** Broadcast when a racer's position changes (RacerActor, NewPosition). */
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnPositionChanged, AActor*, Racer, int32, Position);

/** Broadcast when the race ends. */
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnRaceFinished);

/**
 * ARaceManager
 *
 * Placed once in the level. Manages:
 *   - Traffic vehicle spawning ahead of the player
 *   - Enemy bike placement
 *   - Position tracking (who is in 1st, 2nd, 3rd, ...)
 *   - Race start / finish logic
 *
 * Blueprint Usage:
 *   1. Drop one ARaceManager actor into the level.
 *   2. Assign TrafficVehicleClass and EnemyBikeClass in the Details panel.
 *   3. Bind OnPositionChanged and OnRaceFinished in BP_GameHUD.
 */
UCLASS()
class ROADRUSH_API ARaceManager : public AActor
{
	GENERATED_BODY()

public:
	ARaceManager();

	virtual void Tick(float DeltaTime) override;

	// ─── Events ──────────────────────────────────────────────────────────────

	UPROPERTY(BlueprintAssignable, Category = "RoadRush|Race")
	FOnPositionChanged OnPositionChanged;

	UPROPERTY(BlueprintAssignable, Category = "RoadRush|Race")
	FOnRaceFinished OnRaceFinished;

	// ─── Config ──────────────────────────────────────────────────────────────

	/** Blueprint class to spawn for traffic. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RoadRush|Traffic")
	TSubclassOf<ATrafficVehicle> TrafficVehicleClass;

	/** Blueprint class to spawn for enemy bikes. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RoadRush|Race")
	TSubclassOf<AEnemyBikePawn> EnemyBikeClass;

	/** How far ahead of the player to spawn traffic (cm). */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RoadRush|Traffic")
	float TrafficSpawnDistance = 3000.f;

	/** Maximum simultaneous traffic vehicles. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RoadRush|Traffic")
	int32 MaxTrafficVehicles = 8;

	/** Time in seconds between traffic spawns */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RoadRush|Traffic", meta = (ClampMin = "0.1"))
	float TrafficSpawnInterval = 2.f;

	/** Number of enemy bikes to spawn at race start. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RoadRush|Race")
	int32 EnemyBikeCount = 4;

	/** Number of lanes on the road. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RoadRush|Traffic")
	int32 LaneCount = 4;

	/** Lane width in cm. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RoadRush|Traffic")
	float LaneWidth = 400.f;

	/** Total race distance in cm (0 = no finish line). */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RoadRush|Race")
	float RaceDistance = 0.f;

	// ─── Blueprint-Callable API ──────────────────────────────────────────────

	/** Kick off the race (spawn enemies + start traffic). */
	UFUNCTION(BlueprintCallable, Category = "RoadRush|Race")
	void StartRace();

	/** Returns the player's current race position (1 = first). */
	UFUNCTION(BlueprintPure, Category = "RoadRush|Race")
	int32 GetPlayerPosition() const;

	/** Returns total number of racers (including player). */
	UFUNCTION(BlueprintPure, Category = "RoadRush|Race")
	int32 GetTotalRacers() const { return Racers.Num(); }

protected:
	virtual void BeginPlay() override;

private:
	/** All racers: player bike + enemy bikes. */
	UPROPERTY()
	TArray<AActor*> Racers;

	UPROPERTY()
	TArray<ATrafficVehicle*> ActiveTraffic;

	ABikePawn* PlayerBike = nullptr;

	float TrafficSpawnTimer = 0.f;

	/** Cached player position for detecting changes without broadcasting every tick. */
	int32 LastPlayerPosition = -1;

	void SpawnTrafficVehicle();
	void SpawnEnemyBikes();
	void UpdatePositions();
};
