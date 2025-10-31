// Fill out your copyright notice in the Description page of Project Settings.


#include "CT_CharacterPlayer.h"

#include "Camera/CameraComponent.h"
#include "CaptainToad/Objects/CT_PlayerCamera.h"
#include "Components/CapsuleComponent.h"
#include "CT_PlayerController.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/SpringArmComponent.h"


ACT_CharacterPlayer::ACT_CharacterPlayer()
{
	GetCapsuleComponent()->InitCapsuleSize(13.0f, 35.0f);

	GetMesh()->SetRelativeLocation(FVector(0.f, 0.f, -92.f));
	GetMesh()->SetRelativeRotation(FRotator(0.f, -90.f, 0.f));
	
	// Don't rotate character to camera direction
	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;


	// This won't update correctly with live coding, which sucks
	TObjectPtr<USpringArmComponent> SpringArm = nullptr;
	SpringArm = CreateDefaultSubobject<USpringArmComponent>(TEXT("SpringArm"));
	if (IsValid(SpringArm))
	{
		SpringArm->SetupAttachment(GetCapsuleComponent());
		SpringArm->SetWorldRotation(FRotator(35.f,0.f,0.f));
		SpringArm->TargetArmLength = 1050.f;
		SpringArm->bEnableCameraLag = true;
		SpringArm->CameraLagSpeed = 3.0f;
		SpringArm->CameraLagMaxDistance = 10.f;
	}

	TObjectPtr<UCameraComponent> PlayerCamera = nullptr;
	PlayerCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("PlayerCamera"));
	
	if (IsValid(PlayerCamera))
	{
		PlayerCamera->SetupAttachment(SpringArm);
		PlayerCamera->bUsePawnControlRotation = false;
	}
}

void ACT_CharacterPlayer::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
	
	if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent))
	{
		EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &ACT_CharacterPlayer::Move);
		EnhancedInputComponent->BindAction(RotateAction, ETriggerEvent::Triggered, this, &ACT_CharacterPlayer::Rotate);
	}
}

void ACT_CharacterPlayer::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);

	if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetPlayerController()->GetLocalPlayer()))
	{
		Subsystem->AddMappingContext(IMC_Player, 0); 
	}

	// Configure character movement
	if (GetCharacterMovement())
	{
		GetCharacterMovement()->SetIsReplicated(true);
		GetCharacterMovement()->bOrientRotationToMovement = true;
		GetCharacterMovement()->MaxWalkSpeed = 150.f;
		GetCharacterMovement()->RotationRate = FRotator(0.0f, 300.0f, 0.0f);
		GetCharacterMovement()->bSnapToPlaneAtStart = true;
	}

	
}

void ACT_CharacterPlayer::Rotate(const FInputActionValue& InputActionValue)
{
	if (Controller && IsValid(PlayerCameraActor))
	{
		// Control Rotation is set by the Player Camera Actor
		// Camera and Control Rotation need to be in sync and Camera Rotation is subject to a bunch of constraints
		// So we're going to let that class handle all things Rotation
		
		PlayerCameraActor->Rotate(InputActionValue);
	}
}

void ACT_CharacterPlayer::Move(const FInputActionValue& InputActionValue)
{
	const FVector2D InputAxisVector = InputActionValue.Get<FVector2D>();
	const FRotator Rotation = GetControlRotation();
	const FRotator YawRotation(0.f, Rotation.Yaw, 0.0f);

	const FVector ForwardDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);
	const FVector RightDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);

	this->AddMovementInput(ForwardDirection, InputAxisVector.Y);
	this->AddMovementInput(RightDirection, InputAxisVector.X);

	if (IsValid(PlayerCameraActor))
	{
		PlayerCameraActor->Move(InputActionValue);
	}
}

ACT_PlayerController* ACT_CharacterPlayer::GetPlayerController()
{
	if (const auto PC = Cast<ACT_PlayerController>(GetController()))
	{
		return PC;
	}

	return nullptr;
}
