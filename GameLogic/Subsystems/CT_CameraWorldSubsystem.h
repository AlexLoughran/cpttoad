// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"

#include "CT_CameraWorldSubsystem.generated.h"

DECLARE_LOG_CATEGORY_EXTERN(LogACT_CameraSubsystem, Error, All);

class ACT_CameraAnchor;
class ACT_PlayerCamera;

UCLASS()
class CAPTAINTOAD_API UCT_CameraWorldSubsystem : public UWorldSubsystem
{
	GENERATED_BODY()

public:

	// Functions --------------------------------------------------------------------------------------------///
	UFUNCTION(BlueprintCallable)
	bool ValidateAndPopulateCameraAnchorSet();
	void BindToTriggerVolumeDelegates();

	
	UFUNCTION(BlueprintCallable)
	ACT_PlayerCamera* SpawnDefaultPlayerCamera(ACT_PlayerController* OwningController);

	UFUNCTION(BlueprintCallable)
	bool SetPlayerCameraDataFromTargetAnchor(ACT_PlayerCamera*& InPlayerCamera, ACT_CameraAnchor*& InNewCameraAnchor);

	UFUNCTION(BlueprintCallable)
	ACT_CameraAnchor* GetDefaultCameraAnchor();

	UFUNCTION()
	void ReceiveOverlapNoticeFromAnchorTriggerVolume(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
	bool bFromSweep, const FHitResult& SweepResult);
	
	// Properties ------------------------------------------------------------------------------------------///
	UPROPERTY(BlueprintReadOnly)
	ACT_CameraAnchor* DefaultCameraAnchor;

	UPROPERTY(BlueprintReadOnly)
	TSet<TObjectPtr<ACT_CameraAnchor>> CameraAnchorSet;
	
};
