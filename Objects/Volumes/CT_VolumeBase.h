// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"

#include "CT_VolumeBase.generated.h"

class UBoxComponent;

UCLASS()
class CAPTAINTOAD_API ACT_VolumeBase : public AActor
{
	GENERATED_BODY()
	
public:
	// Functions ----------------------------------------------------------------------------------------------///
	ACT_VolumeBase(const FObjectInitializer& ObjectInitializer);

	// Properties ---------------------------------------------------------------------------------------------///
	UPROPERTY()
	TObjectPtr<UBoxComponent> BoxComponent;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, meta=(AllowPrivateAccess="true"))
	FCollisionProfileName CollisionProfile;

protected:
#if WITH_EDITOR
	bool bIAmSelected = false;
	void OnSelectionChanged(UObject* SelectedObject);
	void ConvertScaleIntoBoxExtent();
	
#endif
};
