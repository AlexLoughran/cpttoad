// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"

#include "CT_DataTypes.generated.h"

class ACT_CameraAnchor;
class ACT_CameraMovementVolume;
class UCT_PlayerCameraDataAsset;


USTRUCT(BlueprintType)
struct FCTPlayerCameraInfo
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly)
	TObjectPtr<ACT_CameraAnchor> CameraAnchor = nullptr;
	
	UPROPERTY(BlueprintReadOnly)
	TObjectPtr<UCT_PlayerCameraDataAsset> PlayerCameraDataAsset = nullptr;

	UPROPERTY(BlueprintReadOnly)
	TObjectPtr<ACT_CameraMovementVolume> CameraMovementVolume = nullptr;

	UPROPERTY(BlueprintReadOnly)
	TObjectPtr<ACT_CameraMovementVolume> PlayerMovementVolume = nullptr;
};

class CAPTAINTOAD_API CT_DataTypes
{
public:

};
