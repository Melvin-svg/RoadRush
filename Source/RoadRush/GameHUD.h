// Copyright Epic Games, Inc. All Rights Reserved.
// GameHUD.h - In-game HUD displaying speed, health, and race position

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "GameHUD.generated.h"

class ABikePawn;
class UHealthComponent;
class ARaceManager;

/**
 * AGameHUD
 *
 * Draws the player HUD:
 *   - Speed (km/h)
 *   - Health bar
 *   - Race position (e.g. "2 / 5")
 *
 * This C++ class exposes data to a UMG Widget Blueprint (WBP_GameHUD) that
 * handles the actual visual layout.
 *
 * Blueprint Usage (BP_GameHUD):
 *   1. Set the Game HUD Class to BP_GameHUD (or AGameHUD) in the GameMode.
 *   2. In BP_GameHUD, override BeginPlay to create and add the WBP_GameHUD widget.
 *   3. Bind widget text blocks to GetSpeedKph, GetHealthPercent, GetPositionText.
 */
UCLASS()
class ROADRUSH_API AGameHUD : public AHUD
{
	GENERATED_BODY()

public:
	AGameHUD();

	virtual void BeginPlay() override;
	virtual void DrawHUD()   override;

	// ─── Blueprint-Callable helpers used by the UMG widget ───────────────────

	/** Returns current speed in km/h. */
	UFUNCTION(BlueprintPure, Category = "RoadRush|HUD")
	float GetSpeedKph() const;

	/** Returns health as 0-1 fraction. */
	UFUNCTION(BlueprintPure, Category = "RoadRush|HUD")
	float GetHealthPercent() const;

	/** Returns formatted position string, e.g. "2 / 5". */
	UFUNCTION(BlueprintPure, Category = "RoadRush|HUD")
	FString GetPositionText() const;

	// ─── Config ──────────────────────────────────────────────────────────────

	/** UMG widget class to create for the HUD overlay. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RoadRush|HUD")
	TSubclassOf<UUserWidget> HUDWidgetClass;

protected:
	UPROPERTY()
	UUserWidget* HUDWidget = nullptr;

private:
	ABikePawn*      PlayerBike   = nullptr;
	UHealthComponent* HealthComp = nullptr;
	ARaceManager*   RaceManager  = nullptr;

	void CacheReferences();
};
