// Fill out your copyright notice in the Description page of Project Settings.


#include "CT_CharacterPlayer.h"

#include "Camera/CameraComponent.h"
#include "CaptainToad/Objects/CT_PlayerCamera.h"
#include "Components/CapsuleComponent.h"
#include "CT_PlayerController.h"
#include "CT_PlayerState.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "CaptainToad/Abilities/CT_AbilitySystemComponent.h"
#include "CaptainToad/Abilities/CT_AbilitySystemHelperComponent.h"
#include "CaptainToad/Character/CT_CharacterMovementComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "CaptainToad/GameLogic/Subsystems/CT_GASAttributeSyncSubsystem.h"
#include "Perception/AIPerceptionStimuliSourceComponent.h"


ACT_CharacterPlayer::ACT_CharacterPlayer(const class FObjectInitializer& ObjectInitializer) :
	Super(ObjectInitializer.SetDefaultSubobjectClass<UCT_CharacterMovementComponent>(ACharacter::CharacterMovementComponentName))
{
	AbilitySystemHelper = CreateDefaultSubobject<UCT_AbilitySystemHelperComponent>(TEXT("AbilitySystemHelper"));
	StimuliSource = CreateDefaultSubobject<UAIPerceptionStimuliSourceComponent>(TEXT("StimuliSource"));
	
	GetCapsuleComponent()->InitCapsuleSize(13.0f, 35.0f);

	GetMesh()->SetRelativeLocation(FVector(0.f, 0.f, -92.f));
	GetMesh()->SetRelativeRotation(FRotator(0.f, -90.f, 0.f));
	
	// Don't rotate character to camera direction
	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;
	
}

void ACT_CharacterPlayer::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
	
	if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent))
	{
		EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &ACT_CharacterPlayer::Move);
		EnhancedInputComponent->BindAction(RotateAction, ETriggerEvent::Triggered, this, &ACT_CharacterPlayer::Rotate);
		EnhancedInputComponent->BindAction(InteractAction, ETriggerEvent::Triggered, this, &ACT_CharacterPlayer::Interact);
		EnhancedInputComponent->BindAction(GhostAction, ETriggerEvent::Ongoing, this, &ACT_CharacterPlayer::GhostSpellBegin);
		EnhancedInputComponent->BindAction(GhostAction, ETriggerEvent::Completed, this, &ACT_CharacterPlayer::GhostSpellEnd);
		EnhancedInputComponent->BindAction(TriggerCloseInteractablesAction, ETriggerEvent::Triggered, this, &ACT_CharacterPlayer::OpenDoor);

		InteractAbilityTag = FGameplayTag::RequestGameplayTag("Input.Player.Interact");
		GhostSpellAbilityTag = FGameplayTag::RequestGameplayTag("Input.Player.GhostAction");
	}
}

void ACT_CharacterPlayer::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);

	if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetCTPlayerController()->GetLocalPlayer()))
	{
		Subsystem->AddMappingContext(IMC_Player, 0); 
	}

	// Configure character movement
	if (GetCharacterMovement())
	{
		GetCharacterMovement()->SetIsReplicated(true);
		GetCharacterMovement()->bOrientRotationToMovement = true;
		//GetCharacterMovement()->MaxWalkSpeed = 150.f;
		GetCharacterMovement()->RotationRate = FRotator(0.0f, 300.0f, 0.0f);
		GetCharacterMovement()->bSnapToPlaneAtStart = true;
	}

	ensure(AbilitySystemHelper->SetASCandReplication());
	AbilitySystemHelper->AddDefaultAbilityElements();
	ensure(InitiateAbilitySystemComponent());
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

void ACT_CharacterPlayer::Interact(const FInputActionValue& InputActionValue)
{
	FGameplayTagContainer AbilityTagsToActivate;
	AbilityTagsToActivate.AddTag(InteractAbilityTag);
	if (UCT_AbilitySystemComponent* ASC = GetCTAbilitySystemComponent())
	{
		ASC->TryActivateAbilitiesByTag(AbilityTagsToActivate, true);
	}
}

void ACT_CharacterPlayer::GhostSpellBegin(const FInputActionValue& InputActionValue)
{
	FGameplayTagContainer AbilityTagsToActivate;
	AbilityTagsToActivate.AddTag(GhostSpellAbilityTag);
	if (UCT_AbilitySystemComponent* ASC = GetCTAbilitySystemComponent())
	{
		ASC->TryActivateAbilitiesByTag(AbilityTagsToActivate, true);
	}
}

void ACT_CharacterPlayer::GhostSpellEnd(const FInputActionValue& InputActionValue)
{
	FGameplayTagContainer AbilityTagsToActivate;
	AbilityTagsToActivate.AddTag(GhostSpellAbilityTag);
	if (UCT_AbilitySystemComponent* ASC = GetCTAbilitySystemComponent())
	{
		ASC->CancelAbilities(&AbilityTagsToActivate);
	}
}

void ACT_CharacterPlayer::OpenDoor(const FInputActionValue& InputActionValue)
{
	FGameplayTagContainer AbilityTagsToActivate;
	AbilityTagsToActivate.AddTag(TriggerCloseInteractablesAbilityTag);
	if (UCT_AbilitySystemComponent* ASC = GetCTAbilitySystemComponent())
	{
		ASC->TryActivateAbilitiesByTag(AbilityTagsToActivate, true);
	}
}

ACT_PlayerController* ACT_CharacterPlayer::GetCTPlayerController() const
{
	if (ACT_PlayerController* PC = Cast<ACT_PlayerController>(GetController()))
	{
		return PC;
	}
	return nullptr;
}

ACT_PlayerState* ACT_CharacterPlayer::GetCTPlayerState() const
{
	if (ACT_PlayerState* PS = GetPlayerState<ACT_PlayerState>())
	{
		return PS;
	}
	return nullptr;
}

UCT_AbilitySystemComponent* ACT_CharacterPlayer::GetCTAbilitySystemComponent() const
{
	if (ACT_PlayerState* PS = GetPlayerState<ACT_PlayerState>())
	{
		return PS->GetCTAbilitySystemComponent();
	}
	return nullptr;
}

void ACT_CharacterPlayer::OnRep_PlayerState()
{
	Super::OnRep_PlayerState();

}

bool ACT_CharacterPlayer::InitiateAbilitySystemComponent()
{
	if (ACT_PlayerState* PS = GetCTPlayerState())
	{
		if (UCT_AbilitySystemComponent* ASC = GetCTAbilitySystemComponent())
		{
			ASC->InitAbilityActorInfo(PS,this);

			if (UCT_CharacterMovementComponent* CMC = Cast<UCT_CharacterMovementComponent>(GetMovementComponent()))
			{
				CMC->InitializeMovementValuesFromAttributeSet(ASC);
				return true;
			}
		}
	}
	return false;
}

void ACT_CharacterPlayer::BeginPlay()
{
	Super::BeginPlay();
	auto* Subsystem = GetWorld()->GetGameInstance()->GetSubsystem<UCT_GASAttributeSyncSubsystem>();
	Subsystem->RestoreAttributes(AbilitySystemComponent);
}

