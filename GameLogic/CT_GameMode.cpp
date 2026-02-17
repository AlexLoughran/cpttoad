// Fill out your copyright notice in the Description page of Project Settings.


#include "CT_GameMode.h"

#include "CaptainToad\GameLogic\Subsystems\CT_CameraWorldSubsystem.h"
#include "CaptainToad/Player/CT_CharacterPlayer.h"
#include "CaptainToad/Player/CT_PlayerController.h"
#include "CaptainToad/Player/CT_PlayerState.h"
#include "GameFramework/GameSession.h"
#include "GameFramework/GameStateBase.h"
#include "GameFramework/HUD.h"
#include "GameFramework/SpectatorPawn.h"

DEFINE_LOG_CATEGORY(LogACT_Gamemode);

ACT_GameMode::ACT_GameMode(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer.DoNotCreateDefaultSubobject(TEXT("Sprite")))
{
	bNetLoadOnClient = false;
	bPauseable = true;
	bStartPlayersAsSpectators = false;
	bUseSeamlessTravel = true;
	
	// Customized Classes include:
	// PlayerController
	// CharacterPlayer
	// PlayerState
	SetCustomizedClasses();

	// Set built in Classes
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

void ACT_GameMode::SetCustomizedClasses()
{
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

	if (IsValid(SelectedPlayerStateClass))
	{
		PlayerStateClass = SelectedPlayerStateClass;
	}
	else
	{
		PlayerStateClass = ACT_PlayerState::StaticClass();
	}
}
void ACT_GameMode::HandleSeamlessTravelPlayer(AController*& C)
{
	Super::HandleSeamlessTravelPlayer(C);
	// RestartPlayerAtPlayerStart(C,FindPlayerStart(C));
	// RestartPlayer(C);
}

