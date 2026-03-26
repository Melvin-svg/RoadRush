// Copyright Epic Games, Inc. All Rights Reserved.
// TrafficVehicle.cpp

#include "TrafficVehicle.h"
#include "HealthComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Engine/World.h"

ATrafficVehicle::ATrafficVehicle()
{
	PrimaryActorTick.bCanEverTick = true;

	VehicleMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("VehicleMesh"));
	SetRootComponent(VehicleMesh);
	VehicleMesh->SetCollisionProfileName(TEXT("Vehicle"));

	HealthComp  = CreateDefaultSubobject<UHealthComponent>(TEXT("HealthComp"));
}

void ATrafficVehicle::BeginPlay()
{
	Super::BeginPlay();

	// Calculate the lateral lane-centre offset (road centre is Y = 0)
	LaneCentreOffset = (LaneIndex * LaneWidth) - (LaneWidth * 0.5f);

	PlayerPawn = UGameplayStatics::GetPlayerPawn(GetWorld(), 0);

	if (HealthComp)
	{
		HealthComp->OnDeath.AddDynamic(this, &ATrafficVehicle::HandleDestroyed);
	}
}

void ATrafficVehicle::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	const float SpeedDir = (Direction == ETrafficDirection::WithTraffic) ? 1.f : -1.f;
	AddActorWorldOffset(FVector(DriveSpeed * SpeedDir * DeltaTime, 0.f, 0.f), true);

	// Despawn when too far behind the player
	if (PlayerPawn)
	{
		const float DistToPlayer = FVector::Dist(GetActorLocation(), PlayerPawn->GetActorLocation());
		if (DistToPlayer > DespawnDistance)
		{
			Destroy();
		}
	}
}

void ATrafficVehicle::HandleDestroyed()
{
	OnVehicleDestroyed();
	Destroy();
}
