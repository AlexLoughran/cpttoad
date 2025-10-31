// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "CT_PlayerCameraDataAsset.generated.h"


UCLASS()
class CAPTAINTOAD_API UCT_PlayerCameraDataAsset : public UPrimaryDataAsset
{
	GENERATED_BODY()
	
public:
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "StartingValues")
	float SpringArmLength_Starting;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "StartingValues")
	FRotator StartingRotation;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Rotation")
	bool bAllowYawRotation;

	// Unlike below, with Pitch Rotation, we don't always want to limit Yaw Rotation, usually we want full 360 degrees of movement
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Rotation", meta = (EditCondition = bAllowYawRotation, EditConditionHides))
	bool bConstrainYawRotation = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Rotation", meta = (EditCondition = bConstrainYawRotation, EditConditionHides, Units="degrees", ClampMin="-179.0", UIMin="-179.0", ClampMax="179.0", UIMax="179.0"))
	float YawRotation_Min;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Rotation", meta = (EditCondition = bConstrainYawRotation, EditConditionHides, Units="degrees", ClampMin="-179.0", UIMin="-179.0", ClampMax="179.0", UIMax="179.0"))
	float YawRotation_Max;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Rotation")
	bool bAllowPitchRotation;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Rotation", meta = (EditCondition = bAllowPitchRotation, EditConditionHides, Units="degrees", ClampMin="-90.0", UIMin="-90.0", ClampMax="90.0", UIMax="90.0"))
	float PitchRotation_Min;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Rotation", meta = (EditCondition = bAllowPitchRotation, EditConditionHides, Units="degrees", ClampMin="-90.0", UIMin="-90.0", ClampMax="90.0", UIMax="90.0"))
	float PitchRotation_Max;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Movement")
	bool bAllowMovement_X;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Movement")
	bool bAllowMovement_Y;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Movement")
	bool bAllowMovement_Z;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Zoom")
	bool bAllowZoom;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Zoom")
	float SpringArmLength_Min;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Zoom")
	float SpringArmLength_Max;
};
