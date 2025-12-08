// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CT_VolumeBase.h"

#include "CT_TriggerVolume.generated.h"

/**
 * 
 */
UCLASS()
class CAPTAINTOAD_API ACT_TriggerVolume : public ACT_VolumeBase
{
	GENERATED_BODY()

	virtual void BeginPlay() override;
};
