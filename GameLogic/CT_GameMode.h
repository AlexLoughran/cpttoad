// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CaptainToad/Player/CT_CharacterPlayer.h"
#include "GameFramework/GameModeBase.h"
#include "CT_GameMode.generated.h"

DECLARE_LOG_CATEGORY_EXTERN(LogACT_Gamemode, Error, All);

class ACT_CameraAnchor;

UCLASS()
class CAPTAINTOAD_API ACT_GameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	//Functions --------------------------------------------------------------------------------------///


protected:
	//Functions -------------------------------------------------------------------------------------///
	ACT_GameMode(const FObjectInitializer& ObjectInitializer);
	virtual void InitGame(const FString& MapName, const FString& Options, FString& ErrorMessage) override;
		
public:
	//Properties -------------------------------------------------------------------------------------///
	UPROPERTY(EditAnywhere)
	TSubclassOf<ACT_CharacterPlayer> SelectedCharacterClass;
	
	UPROPERTY(EditAnywhere)
	TSubclassOf<ACT_PlayerController> SelectedControllerClass;

protected:
	//Properties -------------------------------------------------------------------------------------///
	

	
};
