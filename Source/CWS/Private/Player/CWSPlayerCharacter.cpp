// Fill out your copyright notice in the Description page of Project Settings.


#include "Player/CWSPlayerCharacter.h"

#include "GameFramework/CharacterMovementComponent.h"
#include "PaperFlipbookComponent.h"
#include "Camera/CameraComponent.h"

#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "Engine/LocalPlayer.h"
#include "GameFramework/PlayerController.h"
#include "InputActionValue.h"
#include "Combat/CWSHealthComponent.h"
#include "Combat/CWSProjectile.h"
#include "Flow/CWSFlowGridComponent.h"
#include "Flow/Output/CWSFlowWeaponBuilder.h"
#include "Player/CWSPlayerController.h"

ACWSPlayerCharacter::ACWSPlayerCharacter()
{
	PrimaryActorTick.bCanEverTick = true;

	// Prevent the character from rotating the camera
	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;

	UCharacterMovementComponent* Movement = GetCharacterMovement();
	Movement->GravityScale = 0.0f;
	Movement->bOrientRotationToMovement = false;

	// Restrict movement to the plane XY
	Movement->SetPlaneConstraintEnabled(true);
	Movement->SetPlaneConstraintNormal(FVector::UpVector);

	// Movement data
	Movement->MaxFlySpeed = 600.0f;
	Movement->BrakingDecelerationFlying = 2000.0f;
	
	GetSprite()->SetRelativeRotation(FRotator(0, 90, -90.0f));
	GetSprite()->SetRelativeLocation(FVector(0, 0, 1.0));
	GetSprite()->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	TopDownCamera = CreateDefaultSubobject<UCameraComponent>(
		TEXT("TopDownCamera")
	);

	TopDownCamera->SetupAttachment(RootComponent);

	TopDownCamera->SetUsingAbsoluteRotation(true);
	TopDownCamera->SetRelativeLocation(FVector(0, 0, 1000.0f));
	TopDownCamera->SetRelativeRotation(FRotator(-90.0, -90.0, 0.0f));

	TopDownCamera->ProjectionMode = ECameraProjectionMode::Orthographic;

	TopDownCamera->OrthoWidth = 1920.0f;

	// Health
	HealthComponent = CreateDefaultSubobject<UCWSHealthComponent>(
		TEXT("Health")
	);

}

void ACWSPlayerCharacter::SetCombatControlsEnabled(bool bEnabled)
{
	bCombatControlsEnabled = bEnabled && !HealthComponent->IsDead();

	if (!bCombatControlsEnabled)
	{
		ConsumeMovementInputVector();
		GetCharacterMovement()->StopMovementImmediately();
	}

	APlayerController* PlayerController = Cast<APlayerController>(GetController());
	ULocalPlayer* LocalPlayer = PlayerController ? PlayerController->GetLocalPlayer() : nullptr;
	if (!LocalPlayer || !PlayerMappingContext)
	{
		return;
	}

	if (UEnhancedInputLocalPlayerSubsystem* InputSubsystem = LocalPlayer->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>())
	{
		if (bCombatControlsEnabled)
		{
			InputSubsystem->AddMappingContext(PlayerMappingContext, 0);
		}
		else
		{
			InputSubsystem->RemoveMappingContext(PlayerMappingContext);
		}
	}
	
}

bool ACWSPlayerCharacter::PrepareForCombat()
{
	return RebuildProjectileSpecs();
}

/**
 * Gets projectile specifications from the Grid.
 * @return True if successful
 */
bool ACWSPlayerCharacter::RebuildProjectileSpecs()
{
	ProjectileSpecs.Reset();

	UCWSFlowGridComponent* Grid = FindComponentByClass<UCWSFlowGridComponent>();

	if (!IsValid(Grid) || !Grid->RecalculateFlow())
	{
		UE_LOG(LogTemp, Warning, TEXT("Could not compute projectile flow"));
		return false;
	}

	return CWSFlowWeaponBuilder::BuildProjectileSpecs(
		*Grid,
		ProjectileSpecs
	);
	
}

void ACWSPlayerCharacter::BeginPlay()
{
	Super::BeginPlay();

	UCharacterMovementComponent* Movement = GetCharacterMovement();

	// Fixate the character on the spawned plane
	Movement->SetPlaneConstraintOrigin(GetActorLocation());

	// Flying ignores gravity and floor requirements (The plane constraint keeps it on the plane)
	Movement->SetMovementMode(MOVE_Flying);

	// Health
	HealthComponent->OnHealthChanged.AddDynamic(
		this,
		&ACWSPlayerCharacter::HandleHealthChanged
	);

	HealthComponent->OnDeath.AddDynamic(
		this,
		&ACWSPlayerCharacter::HandleDeath
	);

	
}

void ACWSPlayerCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	SetCombatControlsEnabled(bCombatControlsEnabled);


	if (UEnhancedInputComponent* EnhancedInput = Cast<UEnhancedInputComponent>(PlayerInputComponent); EnhancedInput)
	{
		if (MoveAction)
		{
			EnhancedInput->BindAction(
				MoveAction,
				ETriggerEvent::Triggered,
				this,
				&ACWSPlayerCharacter::Move
			);
		}

		if (FireAction)
		{
			EnhancedInput->BindAction(
				FireAction,
				ETriggerEvent::Triggered,
				this,
				&ACWSPlayerCharacter::Fire
			);
		}
	}
}

void ACWSPlayerCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (!bCombatControlsEnabled)
	{
		return;
	}
	
	// TMP
	if (HealthComponent->IsDead())
	{
		return;
	}

	
	
	const ACWSPlayerController* PlayerController = Cast<ACWSPlayerController>(GetController());
	if (!PlayerController)
	{
		return;
	}

	FVector AimDirection;

	if (!PlayerController->GetMouseAimDirection(
		GetActorLocation(),
		AimDirection
	))
	{
		return;
	}
	// Save value for aiming purposes
	CurrentAimDirection = AimDirection;
	
	const float AimYaw = AimDirection.Rotation().Yaw + AimRotationOffsetDegrees;

	SetActorRotation(FRotator(0.0f, AimYaw, 0.0f));
}

void ACWSPlayerCharacter::Move(const FInputActionValue& Value)
{
	const FVector2D Direction = Value.Get<FVector2D>();

	AddMovementInput(FVector::ForwardVector, Direction.X);
	AddMovementInput(FVector::RightVector, Direction.Y);
}

void ACWSPlayerCharacter::Fire()
{
	if (!ProjectileClass || ProjectileSpecs.IsEmpty())
	{
		return;
	}

	UWorld* World = GetWorld();

	if (!World)
	{
		return;
	}

	// Check if we can fire
	const double CurrentTime = World->GetTimeSeconds();
	if (CurrentTime < NextAllowedFireTime)
	{
		return;
	}
	NextAllowedFireTime = CurrentTime + FireInterval;

	for (const FCWSProjectileSpec& Spec : ProjectileSpecs)
	{
		const FVector ShotDirection = CurrentAimDirection.RotateAngleAxis(
			Spec.AimOffsetDegrees,
			FVector::UpVector
		);

		const FVector SpawnLocation = GetActorLocation() + ShotDirection * ProjectileSpawnDistance;
		const FTransform SpawnTransform(
			ShotDirection.Rotation(),
			SpawnLocation
		);

		ACWSProjectile* Projectile = World->SpawnActorDeferred<ACWSProjectile>(
			ProjectileClass,
			SpawnTransform,
			this,
			this,
			ESpawnActorCollisionHandlingMethod::AlwaysSpawn
		);

		if (!IsValid(Projectile))
		{
			continue;
		}

		Projectile->SetFlow(Spec.Flow);
		Projectile->FinishSpawning(SpawnTransform);

		if (IsValid(Projectile))
		{
				Projectile->Launch(ShotDirection);
		}
	}
	
}

void ACWSPlayerCharacter::HandleHealthChanged(float CurrentHealth, float MaxHealth)
{
	UE_LOG(
	LogTemp,
	Log,
	TEXT("Player health: %.1f / %.1f"),
	CurrentHealth,
	MaxHealth
);
}

void ACWSPlayerCharacter::HandleDeath(AActor* DeadActor)
{
	if (DeadActor == this)
	{
		SetCombatControlsEnabled(false);
		if (APlayerController* PlayerController = Cast<APlayerController>(GetController()); PlayerController && PlayerMappingContext)
		{
			PlayerController->StopMovement();
			DisableInput(PlayerController);
		}
	}
}
