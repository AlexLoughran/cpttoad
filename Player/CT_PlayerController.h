// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CT_PlayerState.h"
#include "CaptainToad/Abilities/CT_AbilitySystemInterface.h"
#include "GameFramework/PlayerController.h"
#include "GenericTeamAgentInterface.h"

#include "CT_PlayerController.generated.h"

class ACT_CameraManager;
class ACT_CharacterPlayer;
class UInputMappingContext;
class UInputAction;

UCLASS()
class CAPTAINTOAD_API ACT_PlayerController : public APlayerController, public IGenericTeamAgentInterface
{
	GENERATED_BODY()

	
public:
	//Functions -----------------------------------------------------------------------------------------------///
	ACT_PlayerController();

	// Handle Team Affiliation
	FGenericTeamId GetGenericTeamId() const override;

	UFUNCTION(BlueprintCallable, Category = "Player Controller")
	void SetGenericTeamID(int ID);
	
	UFUNCTION(BlueprintCallable,  Category = "Player Controller")
	ACT_CharacterPlayer* GetCTCharacterPlayer() const;

	UFUNCTION(BlueprintCallable,  Category = "Player Controller")
	ACT_PlayerState* GetCTPlayerState() const;

	
	
	//Properties ----------------------------------------------------------------------------------------------///

protected:
	//Functions -----------------------------------------------------------------------------------------------///
	virtual void SetupInputComponent() override;
	virtual void OnPossess(APawn* PossessedPawn) override;
	
	UFUNCTION()
	void ReactToCameraFinishingSetup(ACT_PlayerCamera* PlayerCamera);
	

	//Properties ----------------------------------------------------------------------------------------------///
	UPROPERTY(EditAnywhere, Category="Input")
	TObjectPtr<UInputMappingContext> IMC_Player;

	UPROPERTY()
	TObjectPtr<ACT_CharacterPlayer> CharacterPlayer;

	FGenericTeamId TeamId;
};
