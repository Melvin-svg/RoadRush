// Copyright Epic Games, Inc. All Rights Reserved.
// GameHUD.cpp

#include "GameHUD.h"
#include "BikePawn.h"
#include "HealthComponent.h"
#include "RaceManager.h"

#include "Blueprint/UserWidget.h"
#include "Kismet/GameplayStatics.h"
#include "EngineUtils.h"

AGameHUD::AGameHUD()
{
}

void AGameHUD::BeginPlay()
{
	Super::BeginPlay();

	CacheReferences();

	// Create and display the UMG HUD widget
	if (HUDWidgetClass)
	{
		HUDWidget = CreateWidget<UUserWidget>(GetWorld(), HUDWidgetClass);
		if (HUDWidget)
		{
			HUDWidget->AddToViewport();
		}
	}
}

void AGameHUD::DrawHUD()
{
	Super::DrawHUD();

	// Fallback canvas drawing when no UMG widget is assigned
	if (!HUDWidget)
	{
		const FString SpeedStr    = FString::Printf(TEXT("Speed: %.0f km/h"), GetSpeedKph());
		const FString HealthStr   = FString::Printf(TEXT("Health: %.0f%%"),    GetHealthPercent() * 100.f);
		const FString PositionStr = FString::Printf(TEXT("Position: %s"),      *GetPositionText());

		const FLinearColor White(1.f, 1.f, 1.f, 1.f);
		DrawText(SpeedStr,    White, 30.f, 30.f);
		DrawText(HealthStr,   White, 30.f, 55.f);
		DrawText(PositionStr, White, 30.f, 80.f);
	}
}

// ─── Blueprint-Callable helpers ──────────────────────────────────────────────

float AGameHUD::GetSpeedKph() const
{
	if (!PlayerBike) return 0.f;
	// CurrentSpeed is in cm/s; convert to km/h: * 0.036
	constexpr float CM_S_TO_KM_H = 0.036f;
	return PlayerBike->CurrentSpeed * CM_S_TO_KM_H;
}

float AGameHUD::GetHealthPercent() const
{
	if (!HealthComp) return 1.f;
	return HealthComp->GetHealthPercent();
}

FString AGameHUD::GetPositionText() const
{
	if (!RaceManager) return TEXT("1 / 1");
	return FString::Printf(TEXT("%d / %d"),
	                       RaceManager->GetPlayerPosition(),
	                       RaceManager->GetTotalRacers());
}

// ─── Private ────────────────────────────────────────────────────────────────

void AGameHUD::CacheReferences()
{
	PlayerBike = Cast<ABikePawn>(UGameplayStatics::GetPlayerPawn(GetWorld(), 0));
	if (PlayerBike)
	{
		HealthComp = PlayerBike->FindComponentByClass<UHealthComponent>();
	}

	// Find the race manager in the world
	for (TActorIterator<ARaceManager> It(GetWorld()); It; ++It)
	{
		RaceManager = *It;
		break;
	}
}
