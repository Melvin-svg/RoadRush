// Copyright Epic Games, Inc. All Rights Reserved.
// BikePawn.cpp - Player motorcycle pawn implementation

#include "BikePawn.h"
#include "CombatComponent.h"
#include "HealthComponent.h"

#include "Camera/CameraComponent.h"
#include "Components/StaticMeshComponent.h"
#include "GameFramework/SpringArmComponent.h"

#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputActionValue.h"

#include "Engine/World.h"
#include "Kismet/GameplayStatics.h"

// ─── Constructor ─────────────────────────────────────────────────────────────

ABikePawn::ABikePawn()
{
	PrimaryActorTick.bCanEverTick = true;

	// ── Bike mesh (root) ──────────────────────────────────────────────────────
	BikeMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("BikeMesh"));
	SetRootComponent(BikeMesh);
	BikeMesh->SetSimulatePhysics(false); // Movement driven manually (not Chaos vehicle)
	BikeMesh->SetCollisionProfileName(TEXT("Pawn"));

	// ── Spring Arm ────────────────────────────────────────────────────────────
	SpringArm = CreateDefaultSubobject<USpringArmComponent>(TEXT("SpringArm"));
	SpringArm->SetupAttachment(BikeMesh);
	SpringArm->TargetArmLength         = 400.f;
	SpringArm->SocketOffset            = FVector(0.f, 0.f, 80.f);
	SpringArm->bUsePawnControlRotation = false;
	SpringArm->bInheritPitch           = false;
	SpringArm->bInheritRoll            = false;
	SpringArm->bInheritYaw             = true;
	SpringArm->bEnableCameraLag        = true;
	SpringArm->CameraLagSpeed          = 6.f;

	// ── Camera ────────────────────────────────────────────────────────────────
	FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
	FollowCamera->SetupAttachment(SpringArm, USpringArmComponent::SocketName);
	FollowCamera->bUsePawnControlRotation = false;

	// ── Combat component ─────────────────────────────────────────────────────
	CombatComp = CreateDefaultSubobject<UCombatComponent>(TEXT("CombatComp"));

	// ── Health component ─────────────────────────────────────────────────────
	HealthComp = CreateDefaultSubobject<UHealthComponent>(TEXT("HealthComp"));
}

// ─── Engine overrides ────────────────────────────────────────────────────────

void ABikePawn::BeginPlay()
{
	Super::BeginPlay();

	// Register Enhanced Input mapping context
	if (APlayerController* PC = Cast<APlayerController>(GetController()))
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem =
		        ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PC->GetLocalPlayer()))
		{
			if (DefaultMappingContext)
			{
				Subsystem->AddMappingContext(DefaultMappingContext, 0);
			}
		}
	}

	// Listen for death events
	if (HealthComp)
	{
		HealthComp->OnDeath.AddDynamic(this, &ABikePawn::HandleRiderDeath);
	}
}

void ABikePawn::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (!bIsCrashed)
	{
		UpdateMovement(DeltaTime);
	}
}

void ABikePawn::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	if (UEnhancedInputComponent* EIC = Cast<UEnhancedInputComponent>(PlayerInputComponent))
	{
		if (ThrottleAction)
		{
			EIC->BindAction(ThrottleAction,  ETriggerEvent::Triggered, this, &ABikePawn::HandleThrottle);
		}
		if (BrakeAction)
		{
			EIC->BindAction(BrakeAction, ETriggerEvent::Started,   this, &ABikePawn::HandleBrakeStart);
			EIC->BindAction(BrakeAction, ETriggerEvent::Completed, this, &ABikePawn::HandleBrakeEnd);
		}
		if (SteerAction)
		{
			EIC->BindAction(SteerAction, ETriggerEvent::Triggered, this, &ABikePawn::HandleSteer);
		}
		if (PunchLeftAction)
		{
			EIC->BindAction(PunchLeftAction,  ETriggerEvent::Started, this, &ABikePawn::HandlePunchLeft);
		}
		if (PunchRightAction)
		{
			EIC->BindAction(PunchRightAction, ETriggerEvent::Started, this, &ABikePawn::HandlePunchRight);
		}
		if (KickLeftAction)
		{
			EIC->BindAction(KickLeftAction,  ETriggerEvent::Started, this, &ABikePawn::HandleKickLeft);
		}
		if (KickRightAction)
		{
			EIC->BindAction(KickRightAction, ETriggerEvent::Started, this, &ABikePawn::HandleKickRight);
		}
	}
}

// ─── Input handlers ──────────────────────────────────────────────────────────

void ABikePawn::HandleThrottle(const FInputActionValue& Value)
{
	ThrottleInput = Value.Get<float>();
}

void ABikePawn::HandleBrakeStart(const FInputActionValue& /*Value*/)
{
	bBraking = true;
}

void ABikePawn::HandleBrakeEnd(const FInputActionValue& /*Value*/)
{
	bBraking      = false;
	ThrottleInput = 0.f;
}

void ABikePawn::HandleSteer(const FInputActionValue& Value)
{
	SteerInput = Value.Get<float>();
}

void ABikePawn::HandlePunchLeft(const FInputActionValue& /*Value*/)
{
	if (CombatComp) CombatComp->PerformPunch(EAttackSide::Left);
}

void ABikePawn::HandlePunchRight(const FInputActionValue& /*Value*/)
{
	if (CombatComp) CombatComp->PerformPunch(EAttackSide::Right);
}

void ABikePawn::HandleKickLeft(const FInputActionValue& /*Value*/)
{
	if (CombatComp) CombatComp->PerformKick(EAttackSide::Left);
}

void ABikePawn::HandleKickRight(const FInputActionValue& /*Value*/)
{
	if (CombatComp) CombatComp->PerformKick(EAttackSide::Right);
}

// ─── Movement ────────────────────────────────────────────────────────────────

void ABikePawn::UpdateMovement(float DeltaTime)
{
	// ── Speed update ────────────────────────────────────────────────────────
	if (bBraking)
	{
		CurrentSpeed = FMath::Max(CurrentSpeed - BrakeForce * DeltaTime, 0.f);
	}
	else if (ThrottleInput > 0.f)
	{
		CurrentSpeed = FMath::Min(CurrentSpeed + Acceleration * DeltaTime * ThrottleInput, MaxSpeed);
	}
	else
	{
		// Natural deceleration when throttle is released
		CurrentSpeed = FMath::Max(CurrentSpeed - Deceleration * DeltaTime, 0.f);
	}

	// Reset steer input each frame so it only persists while held
	const float FrameSteer = SteerInput;
	SteerInput              = 0.f;
	ThrottleInput           = 0.f;

	// ── Steering (yaw rotation) ──────────────────────────────────────────────
	if (CurrentSpeed > 10.f && FMath::Abs(FrameSteer) > 0.01f)
	{
		const float SpeedFraction  = FMath::Clamp(CurrentSpeed / MaxSpeed, 0.f, 1.f);
		const float YawDelta       = FrameSteer * TurnRate * DeltaTime * SpeedFraction;
		AddActorLocalRotation(FRotator(0.f, YawDelta, 0.f));
	}

	// ── Translate forward ────────────────────────────────────────────────────
	const FVector ForwardMove = GetActorForwardVector() * CurrentSpeed * DeltaTime;
	AddActorWorldOffset(ForwardMove, true /*sweep*/);

	// ── Lean must be updated here so it uses FrameSteer before it was cleared ─
	UpdateLean(DeltaTime, FrameSteer);
}

void ABikePawn::UpdateLean(float DeltaTime, float LeanInput)
{
	const float TargetLean  = -LeanInput * MaxLeanAngle; // negative = lean right when turning right
	CurrentLeanAngle        = FMath::FInterpTo(CurrentLeanAngle, TargetLean, DeltaTime, LeanSpeed);

	FRotator MeshRotation   = BikeMesh->GetRelativeRotation();
	MeshRotation.Roll       = CurrentLeanAngle;
	BikeMesh->SetRelativeRotation(MeshRotation);
}

// ─── Crash ───────────────────────────────────────────────────────────────────

void ABikePawn::NotifyHit(UPrimitiveComponent* MyComp, AActor* Other,
                          UPrimitiveComponent* OtherComp, bool bSelfMoved,
                          FVector HitLocation, FVector HitNormal,
                          FVector NormalImpulse, const FHitResult& Hit)
{
	Super::NotifyHit(MyComp, Other, OtherComp, bSelfMoved, HitLocation, HitNormal, NormalImpulse, Hit);

	// Only trigger a crash above a velocity threshold to avoid minor scrapes
	const float ImpactSpeed = NormalImpulse.Size();

	if (!bIsCrashed && ImpactSpeed > CrashImpactThreshold)
	{
		bIsCrashed = true;
		UE_LOG(LogTemp, Warning, TEXT("BikePawn: Crash detected! Impact speed: %.1f"), ImpactSpeed);

		// Apply crash damage proportional to impact speed
		if (HealthComp)
		{
			const float CrashDamage = FMath::Clamp((ImpactSpeed - CrashImpactThreshold) * CrashDamageMultiplier, MinCrashDamage, MaxCrashDamage);
			HealthComp->ApplyDamage(CrashDamage);
		}

		OnBikeCrash(NormalImpulse);
	}
}

void ABikePawn::ResetAfterCrash()
{
	bIsCrashed   = false;
	CurrentSpeed = 0.f;
	UE_LOG(LogTemp, Log, TEXT("BikePawn: Reset after crash."));
}

// ─── Death ───────────────────────────────────────────────────────────────────

void ABikePawn::HandleRiderDeath()
{
	bIsCrashed   = true; // Stop all movement
	CurrentSpeed = 0.f;
	OnRiderDeath();
}
