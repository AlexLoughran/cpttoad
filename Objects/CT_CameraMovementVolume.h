// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "CT_CameraMovementVolume.generated.h"

class UBoxComponent;

UCLASS()
class CAPTAINTOAD_API ACT_CameraMovementVolume : public AActor
{
	GENERATED_BODY()
	
public:	

	// Functions ----------------------------------------------------------------------------------------------///
	ACT_CameraMovementVolume();
	
	// Properties ---------------------------------------------------------------------------------------------///
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TObjectPtr<UBoxComponent> BoxComponent;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, meta=(AllowPrivateAccess="true"))
	FCollisionProfileName CollisionProfile;
};
