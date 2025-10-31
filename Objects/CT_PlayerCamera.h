// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CaptainToad/Data/CT_DataTypes.h"
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "InputActionValue.h"

#include "CT_PlayerCamera.generated.h"

class ACT_CharacterPlayer;
class UCameraComponent;
class USceneComponent;
class USpringArmComponent;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnPlayerCameraInitiatedSignature,ACT_PlayerCamera*,PlayerCamera);

UCLASS()
class CAPTAINTOAD_API ACT_PlayerCamera : public AActor
{
	GENERATED_BODY()
	
public:
	// Functions: ------------------------------------------------------------------------------------------------///
	ACT_PlayerCamera();

	virtual void BeginPlay() override;
	
	// @CT TODO: 10/31/2025
	// Add Zoom functionality or remove it from the Data Asset
	void Rotate(const FInputActionValue& InputActionValue);
	void Move(const FInputActionValue& InputActionValue);

	UFUNCTION()
	void SetPlayerCameraInfoOnCamera(const FCTPlayerCameraInfo& OutPlayerCameraInfo);
	
	// Properties: ------------------------------------------------------------------------------------------------///
	UPROPERTY(BlueprintAssignable)
	FOnPlayerCameraInitiatedSignature OnPlayerCameraInitiated;

	UPROPERTY(BlueprintReadWrite)
	TObjectPtr<USpringArmComponent> SpringArmComponent = nullptr;

	UPROPERTY(BlueprintReadWrite)
	TObjectPtr<UCameraComponent> CameraComponent = nullptr;

	UPROPERTY(BlueprintReadOnly)
	FCTPlayerCameraInfo CurrentPlayerCameraInfo;

	UPROPERTY(BlueprintReadOnly)
	TObjectPtr<ACT_CharacterPlayer> OwnerCharacter;
};


