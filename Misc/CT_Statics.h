// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CaptainToad/Player/CT_CharacterPlayer.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "CT_Statics.generated.h"

class ACT_CameraMovementVolume;
class ACT_PlayerController;

UCLASS()
class CAPTAINTOAD_API UCT_Statics : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:
	UCT_Statics(const FObjectInitializer& ObjectInitializer);

	UFUNCTION(BlueprintCallable, Category = "UCT_Statics")
	static ACT_PlayerController* GetACTPlayerController(UObject* Object);

	UFUNCTION(BlueprintCallable, Category = "UCT_Statics")
	static FVector MapWorldLocationBetweenVolumes(const FVector& ActorLocation, ACT_CameraMovementVolume* ActorVolume, ACT_CameraMovementVolume* SecondVolume);
	
};
