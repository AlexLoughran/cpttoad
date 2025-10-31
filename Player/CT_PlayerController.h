// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"

#include "CT_PlayerController.generated.h"

class ACT_CameraManager;
class ACT_CharacterPlayer;
class UInputMappingContext;
class UInputAction;

UCLASS()
class CAPTAINTOAD_API ACT_PlayerController : public APlayerController
{
	GENERATED_BODY()

	
public:
	//Functions -----------------------------------------------------------------------------------------------///
	ACT_PlayerController();

	//Properties ----------------------------------------------------------------------------------------------///

protected:
	//Functions -----------------------------------------------------------------------------------------------///
	virtual void SetupInputComponent() override;
	virtual void OnPossess(APawn* PossessedPawn) override;

	UFUNCTION()
	void ReactToCameraFinishingSetup(ACT_PlayerCamera* PlayerCamera);
	ACT_CharacterPlayer* GetACTCharacter();

	//Properties ----------------------------------------------------------------------------------------------///
	UPROPERTY(EditAnywhere, Category="Input")
	TObjectPtr<UInputMappingContext> IMC_Player;

	UPROPERTY()
	TObjectPtr<ACT_CharacterPlayer> CharacterPlayer;
	
};
