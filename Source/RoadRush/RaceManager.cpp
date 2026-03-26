// Copyright Epic Games, Inc. All Rights Reserved.
// RaceManager.cpp

#include "RaceManager.h"
#include "TrafficVehicle.h"
#include "EnemyBikePawn.h"
#include "BikePawn.h"

#include "Engine/World.h"
#include "Kismet/GameplayStatics.h"
#include "EngineUtils.h"

ARaceManager::ARaceManager()
{
	PrimaryActorTick.bCanEverTick = true;
}

void ARaceManager::BeginPlay()
{
	Super::BeginPlay();

	PlayerBike = Cast<ABikePawn>(UGameplayStatics::GetPlayerPawn(GetWorld(), 0));
	if (PlayerBike)
	{
		Racers.Add(PlayerBike);
	}
}

void ARaceManager::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	// Periodically spawn traffic
	TrafficSpawnTimer += DeltaTime;
	if (TrafficSpawnTimer >= TrafficSpawnInterval)
	{
		TrafficSpawnTimer = 0.f;
		if (ActiveTraffic.Num() < MaxTrafficVehicles)
		{
			SpawnTrafficVehicle();
		}
	}

	UpdatePositions();
}

// ─── Public API ─────────────────────────────────────────────────────────────

void ARaceManager::StartRace()
{
	SpawnEnemyBikes();
	UE_LOG(LogTemp, Log, TEXT("RaceManager: Race started! %d enemies spawned."), EnemyBikeCount);
}

int32 ARaceManager::GetPlayerPosition() const
{
	if (!PlayerBike) return 1;

	const float PlayerX = PlayerBike->GetActorLocation().X;
	int32 Position      = 1;

	for (AActor* Racer : Racers)
	{
		if (Racer && Racer != PlayerBike)
		{
			if (Racer->GetActorLocation().X > PlayerX)
			{
				++Position;
			}
		}
	}
	return Position;
}

// ─── Private ────────────────────────────────────────────────────────────────

void ARaceManager::SpawnTrafficVehicle()
{
	if (!TrafficVehicleClass || !PlayerBike) return;

	// Pick a random lane
	const int32 Lane = FMath::RandRange(0, LaneCount - 1);

	// Spawn ahead of the player
	FVector SpawnLocation = PlayerBike->GetActorLocation()
	                      + PlayerBike->GetActorForwardVector() * TrafficSpawnDistance;
	SpawnLocation.Y       = (Lane * LaneWidth) - (LaneWidth * (LaneCount * 0.5f));
	SpawnLocation.Z       = PlayerBike->GetActorLocation().Z;

	FActorSpawnParameters Params;
	Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButSkip;

	ATrafficVehicle* NewVehicle = GetWorld()->SpawnActor<ATrafficVehicle>(
		TrafficVehicleClass, SpawnLocation, FRotator::ZeroRotator, Params);

	if (NewVehicle)
	{
		NewVehicle->LaneIndex = Lane;
		ActiveTraffic.Add(NewVehicle);
	}
}

void ARaceManager::SpawnEnemyBikes()
{
	if (!EnemyBikeClass || !PlayerBike) return;

	for (int32 i = 0; i < EnemyBikeCount; ++i)
	{
		// Stagger enemies behind the player at race start
		const float BackOffset = 400.f + i * 300.f;
		FVector SpawnLocation  = PlayerBike->GetActorLocation()
		                       - PlayerBike->GetActorForwardVector() * BackOffset;
		SpawnLocation.Y       += (i % 2 == 0) ? -200.f : 200.f; // Alternate lanes

		FActorSpawnParameters Params;
		Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButDontSpawnIfColliding;

		AEnemyBikePawn* Enemy = GetWorld()->SpawnActor<AEnemyBikePawn>(
			EnemyBikeClass, SpawnLocation, PlayerBike->GetActorRotation(), Params);

		if (Enemy)
		{
			Racers.Add(Enemy);
		}
	}
}

void ARaceManager::UpdatePositions()
{
	// Sort racers by forward distance (X axis).  Broadcast if position changed.
	const int32 PlayerPos = GetPlayerPosition();

	if (PlayerPos != LastPlayerPosition)
	{
		LastPlayerPosition = PlayerPos;
		OnPositionChanged.Broadcast(PlayerBike, PlayerPos);
	}
}
