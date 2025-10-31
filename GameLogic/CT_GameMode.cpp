// Fill out your copyright notice in the Description page of Project Settings.


#include "CT_GameMode.h"

#include "CaptainToad\GameLogic\Subsystems\CT_CameraWorldSubsystem.h"
#include "CaptainToad/Player/CT_CharacterPlayer.h"
#include "CaptainToad/Player/CT_PlayerController.h"
#include "GameFramework/GameSession.h"
#include "GameFramework/GameStateBase.h"
#include "GameFramework/HUD.h"
#include "GameFramework/PlayerState.h"
#include "GameFramework/SpectatorPawn.h"

DEFINE_LOG_CATEGORY(LogACT_Gamemode);

ACT_GameMode::ACT_GameMode(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer.DoNotCreateDefaultSubobject(TEXT("Sprite")))
{
	bNetLoadOnClient = false;
	bPauseable = true;
	bStartPlayersAsSpectators = false;

	if (IsValid(SelectedCharacterClass))
	{
		DefaultPawnClass = SelectedCharacterClass;
	}
	else
	{
		DefaultPawnClass = ACT_CharacterPlayer::StaticClass();
	}

	if (IsValid(SelectedControllerClass))
	{
		PlayerControllerClass = SelectedControllerClass;	
	}
	else
	{
		PlayerControllerClass = ACT_PlayerController::StaticClass();
	}
	
	PlayerStateClass = APlayerState::StaticClass();
	GameStateClass = AGameStateBase::StaticClass();
	HUDClass = AHUD::StaticClass();
	GameSessionClass = AGameSession::StaticClass();
	SpectatorClass = ASpectatorPawn::StaticClass();
	ReplaySpectatorPlayerControllerClass = APlayerController::StaticClass();
	ServerStatReplicatorClass = AServerStatReplicator::StaticClass();
}


void ACT_GameMode::InitGame(const FString& MapName, const FString& Options, FString& ErrorMessage)
{
	Super::InitGame(MapName, Options, ErrorMessage);

	UCT_CameraWorldSubsystem* CameraWorldSubsystem = GetWorld()->GetSubsystem<UCT_CameraWorldSubsystem>();
	check(IsValid(CameraWorldSubsystem))
	check(CameraWorldSubsystem->ValidateAndPopulateCameraAnchorSet());
	CameraWorldSubsystem->BindToTriggerVolumeDelegates();
}



