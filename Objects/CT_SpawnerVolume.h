// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Volumes/CT_VolumeBase.h"

#include "CT_SpawnerVolume.generated.h"

class UBoxComponent;

UCLASS()
class CAPTAINTOAD_API ACT_SpawnerVolume : public ACT_VolumeBase
{
	GENERATED_BODY()
	
public:
	// Functions ----------------------------------------------------------------------------------------------///
	ACT_SpawnerVolume(const FObjectInitializer& ObjectInitializer);

	UFUNCTION()
	void OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);
};
