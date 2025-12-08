// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "CT_LevelTravelSubsystem.generated.h"

/**
 * 
 */
UCLASS()
class CAPTAINTOAD_API UCT_LevelTravelSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = LevelTravel)
	float TestValue = 0.0f;

	
	
};
