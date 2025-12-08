// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Volumes/CT_VolumeBase.h"

#include "CT_CameraMovementVolume.generated.h"

UCLASS()
class CAPTAINTOAD_API ACT_CameraMovementVolume : public ACT_VolumeBase
{
	GENERATED_BODY()
	
public:
	// Functions ----------------------------------------------------------------------------------------------///
	ACT_CameraMovementVolume(const FObjectInitializer& ObjectInitializer);

	// Properties ---------------------------------------------------------------------------------------------///
	
};
