// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "CT_CharacterPlayer.generated.h"

class ACT_PlayerCamera;
class ACT_PlayerController;
class UCameraComponent;
class UInputAction;
class UInputMappingContext;
class USpringArmComponent;
struct FInputActionValue;

UCLASS()
class CAPTAINTOAD_API ACT_CharacterPlayer : public ACharacter
{
	GENERATED_BODY()

public:
// Functions ------------------------------------------------------------------------------------------------------------------

	ACT_CharacterPlayer();
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
	virtual void PossessedBy(AController* NewController) override;
	
	void Rotate(const FInputActionValue& InputActionValue);
	void Move(const FInputActionValue& InputActionValue);
	
	UFUNCTION(BlueprintCallable)
	ACT_PlayerController* GetPlayerController();

	// Properties ------------------------------------------------------------------------------------------------------------------
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	TObjectPtr<USkeletalMeshComponent> PawnMesh;

	UPROPERTY(BlueprintReadWrite, EditDefaultsOnly)
	TObjectPtr<UInputMappingContext> IMC_Player;

	UPROPERTY(BlueprintReadWrite, EditDefaultsOnly)
	TObjectPtr<UInputAction> MoveAction;

	UPROPERTY(BlueprintReadWrite, EditDefaultsOnly)
	TObjectPtr<UInputAction> RotateAction;

	UPROPERTY(BlueprintReadOnly)
	ACT_PlayerCamera* PlayerCameraActor; 
	
};


