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

	/** Maps a world location from the local space of one volume to the local space of another volume. */
	UFUNCTION(BlueprintCallable, Category = "UCT_Statics")
	static FVector MapWorldLocationBetweenVolumes(const FVector& ActorLocation, ACT_VolumeBase* ActorVolume, ACT_VolumeBase* SecondVolume);

	/** Finds the Z-Position of bottom edge of a Volume - use buffer value to cheat the edge up if Volume overlaps terrain*/
	UFUNCTION(BlueprintCallable, Category = "UCT_Statics")
	static float CalculateVolumeBottomEdge(ACT_VolumeBase* Volume, float BufferPercentage = 0.0f);
	
};
