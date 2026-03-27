// Copyright Epic Games, Inc. All Rights Reserved.
// BikePawn.h - Player-controlled motorcycle pawn (STEP 1 & 2)

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "BikePawn.generated.h"

class UStaticMeshComponent;
class USpringArmComponent;
class UCameraComponent;
class UCombatComponent;
class UHealthComponent;
class UInputMappingContext;
class UInputAction;
struct FInputActionValue;

/**
 * ABikePawn
 *
 * The player-controlled motorcycle. Handles:
 *   - Physics-based acceleration, braking, and steering
 *   - Camera follow via a Spring Arm
 *   - Lean animation while turning
 *   - Delegating combat to UCombatComponent
 *   - Delegating health to UHealthComponent
 *
 * Blueprint Usage (BP_BikePawn):
 *   1. Reparent BP_BikePawn to ABikePawn.
 *   2. Assign a skeletal/static mesh to BikeMesh.
 *   3. Assign Enhanced Input actions and mapping context in the Details panel.
 *   4. Tweak acceleration, top speed, and lean angle sliders.
 */
UCLASS()
class ROADRUSH_API ABikePawn : public APawn
{
	GENERATED_BODY()

public:
	ABikePawn();

	// ─── Components ──────────────────────────────────────────────────────────

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "RoadRush|Components")
	UStaticMeshComponent* BikeMesh = nullptr;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "RoadRush|Components")
	USpringArmComponent* SpringArm = nullptr;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "RoadRush|Components")
	UCameraComponent* FollowCamera = nullptr;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "RoadRush|Components")
	UCombatComponent* CombatComp = nullptr;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "RoadRush|Components")
	UHealthComponent* HealthComp = nullptr;

	// ─── Movement Config ─────────────────────────────────────────────────────

	/** Maximum forward speed (cm/s). */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RoadRush|Movement")
	float MaxSpeed = 2000.f;

	/** How quickly the bike accelerates (cm/s²). */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RoadRush|Movement")
	float Acceleration = 800.f;

	/** How quickly the bike decelerates when no input is given (cm/s²). */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RoadRush|Movement")
	float Deceleration = 600.f;

	/** Braking deceleration when brake input is active (cm/s²). */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RoadRush|Movement")
	float BrakeForce = 1200.f;

	/** Turning speed multiplier (degrees/s per unit of input). */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RoadRush|Movement")
	float TurnRate = 90.f;

	/** Maximum lean angle in degrees while cornering. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RoadRush|Movement")
	float MaxLeanAngle = 25.f;

	/** How quickly the bike lerps to the target lean angle. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RoadRush|Movement")
	float LeanSpeed = 8.f;

	// ─── Crash Config ────────────────────────────────────────────────────────

	UPROPERTY(EditAnywhere, Category = "RoadRush|Crash")
	float CrashImpactThreshold = 500.f;

	UPROPERTY(EditAnywhere, Category = "RoadRush|Crash")
	float CrashDamageMultiplier = 0.05f;

	UPROPERTY(EditAnywhere, Category = "RoadRush|Crash")
	float MinCrashDamage = 5.f;

	UPROPERTY(EditAnywhere, Category = "RoadRush|Crash")
	float MaxCrashDamage = 50.f;

	// ─── Enhanced Input ──────────────────────────────────────────────────────

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "RoadRush|Input")
	UInputMappingContext* DefaultMappingContext = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "RoadRush|Input")
	UInputAction* ThrottleAction = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "RoadRush|Input")
	UInputAction* BrakeAction = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "RoadRush|Input")
	UInputAction* SteerAction = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "RoadRush|Input")
	UInputAction* PunchLeftAction = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "RoadRush|Input")
	UInputAction* PunchRightAction = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "RoadRush|Input")
	UInputAction* KickLeftAction = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "RoadRush|Input")
	UInputAction* KickRightAction = nullptr;

	// ─── State (readable from C++ and Blueprints) ────────────────────────────

	/** Current forward speed in cm/s. Read by GameHUD and AIController. */
	UPROPERTY(BlueprintReadOnly, Category = "RoadRush|State")
	float CurrentSpeed = 0.f;

	UPROPERTY(BlueprintReadOnly, Category = "RoadRush|State")
	bool bIsCrashed = false;

	// ─── Blueprint Events ────────────────────────────────────────────────────

	/** Called when the bike crashes (collision threshold exceeded). */
	UFUNCTION(BlueprintImplementableEvent, Category = "RoadRush|Events")
	void OnBikeCrash(FVector ImpactVelocity);

	/** Called when the rider dies (health reaches zero). */
	UFUNCTION(BlueprintImplementableEvent, Category = "RoadRush|Events")
	void OnRiderDeath();

	// ─── Blueprint-Callable helpers ──────────────────────────────────────────

	/** Resets the bike after a crash (called from Blueprint after a delay). */
	UFUNCTION(BlueprintCallable, Category = "RoadRush|State")
	void ResetAfterCrash();

protected:
	virtual void BeginPlay()  override;
	virtual void Tick(float DeltaTime) override;
	virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;

private:
	// Raw input values captured each frame
	float ThrottleInput = 0.f;
	float SteerInput    = 0.f;
	bool  bBraking      = false;

	// Current lean roll (degrees)
	float CurrentLeanAngle = 0.f;

	// ─── Input handlers ──────────────────────────────────────────────────────
	void HandleThrottle(const FInputActionValue& Value);
	void HandleBrakeStart(const FInputActionValue& Value);
	void HandleBrakeEnd(const FInputActionValue& Value);
	void HandleSteer(const FInputActionValue& Value);
	void HandlePunchLeft(const FInputActionValue& Value);
	void HandlePunchRight(const FInputActionValue& Value);
	void HandleKickLeft(const FInputActionValue& Value);
	void HandleKickRight(const FInputActionValue& Value);

	// ─── Physics helpers ─────────────────────────────────────────────────────
	void UpdateMovement(float DeltaTime);

	/** Updated each frame in UpdateMovement so UpdateLean reads the correct value. */
	void UpdateLean(float DeltaTime, float LeanInput);

	// ─── Crash handling ──────────────────────────────────────────────────────
	virtual void NotifyHit(UPrimitiveComponent* MyComp, AActor* Other,
	                       UPrimitiveComponent* OtherComp, bool bSelfMoved,
	                       FVector HitLocation, FVector HitNormal,
	                       FVector NormalImpulse, const FHitResult& Hit) override;

	/** Delegate handle for HealthComponent death event. */
	UFUNCTION()
	void HandleRiderDeath();
};
