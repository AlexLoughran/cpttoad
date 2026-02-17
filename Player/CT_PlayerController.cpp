// Fill out your copyright notice in the Description page of Project Settings.


#include "CT_PlayerController.h"
#include "CT_CharacterPlayer.h"
#include "EnhancedInputComponent.h"
#include "CaptainToad/GameLogic/Subsystems/CT_CameraWorldSubsystem.h"
#include "CaptainToad/Objects/CT_PlayerCamera.h"


ACT_PlayerController::ACT_PlayerController()
{
	bReplicates = true;
	SetGenericTeamID(10);
}

void ACT_PlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();

	UEnhancedInputComponent* EnhancedInputComponent = CastChecked<UEnhancedInputComponent>(InputComponent);
}

void ACT_PlayerController::OnPossess(APawn* PossessedPawn)
{
	Super::OnPossess(PossessedPawn);
	CharacterPlayer = Cast<ACT_CharacterPlayer>(PossessedPawn);

	UCT_CameraWorldSubsystem* CameraWorldSubsystem = GetWorld()->GetSubsystem<UCT_CameraWorldSubsystem>();
	if (IsValid(CameraWorldSubsystem))
	{
		if (ACT_PlayerCamera* PlayerCameraActor = CameraWorldSubsystem->SpawnDefaultPlayerCamera(this))
		{
			PlayerCameraActor->OnPlayerCameraInitiated.AddUniqueDynamic(this, &ACT_PlayerController::ReactToCameraFinishingSetup);
			ACT_CharacterPlayer* CharacterPlayerActor = Cast<ACT_CharacterPlayer>( GetPawn());

			if (IsValid(CharacterPlayerActor))
			{
				PlayerCameraActor->OwnerCharacter = Cast<ACT_CharacterPlayer>( GetPawn());
				CharacterPlayerActor->PlayerCameraActor = PlayerCameraActor;
			}
		}
		else
		{
			FString TestMsg = FString::Printf(TEXT("A Default Player Camera was unable to spawn correctly"));
			GEngine->AddOnScreenDebugMessage(INDEX_NONE, 60.0f, FColor::Red, TestMsg);
		}
	}
}

FGenericTeamId ACT_PlayerController::GetGenericTeamId() const
{
	return TeamId;
}

void ACT_PlayerController::SetGenericTeamID(int ID)
{
	TeamId = ID;
}

void ACT_PlayerController::ReactToCameraFinishingSetup(ACT_PlayerCamera* PlayerCamera)
{
	SetViewTargetWithBlend(PlayerCamera);
}

ACT_CharacterPlayer* ACT_PlayerController::GetCTCharacterPlayer() const
{
	if (ACT_CharacterPlayer* CP = Cast<ACT_CharacterPlayer>(GetPawn()))
	{
		return CP;
	}
	return nullptr;
}

ACT_PlayerState* ACT_PlayerController::GetCTPlayerState() const
{
	if (ACT_PlayerState* PS = GetCTCharacterPlayer()->GetCTPlayerState())
	{
		return PS;
	}
	return nullptr;
}