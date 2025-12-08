// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CaptainToad/Objects/CT_SpawnerVolume.h"
#include "Subsystems/WorldSubsystem.h"
#include "CT_SpawningWorldSubsystem.generated.h"

class ACT_SpawnerObject;
class UCT_SpawningGroupWrapper;
class ACT_CharacterNPC;

DECLARE_LOG_CATEGORY_EXTERN(LogSpawningSubsystem, Error, All);

UCLASS()
class CAPTAINTOAD_API UCT_SpawningWorldSubsystem : public UWorldSubsystem
{
	GENERATED_BODY()

public:
	// Functions ------------------------------------------------------------------------------------------------///
	virtual void OnWorldBeginPlay(UWorld& InWorld) override;
	void NotifySubsystemThatSpawnerIsFinishedSettingUp();
	void ActivateSpawnerUsingVolume(ACT_SpawnerVolume* Volume);
	void SpawnEntityFromGroup(UCT_SpawningGroupWrapper* SpawningGroup);
	void SpawnEntityObject(UCT_SpawningGroupWrapper* SpawningGroup);
	void SpawnEntityNPC(UCT_SpawningGroupWrapper* SpawningGroup);
	FTransform SelectTransformFromSpawningGroup(UCT_SpawningGroupWrapper* SpawningGroup);

	UFUNCTION(BlueprintCallable)
	bool ValidateSpawningDataAsset(UCT_SpawningDataAsset* SpawningDataAsset);

	UFUNCTION()
	void AddSpawningGroup(UCT_SpawningGroupWrapper* SpawningGroup);
	
	// Properties -----------------------------------------------------------------------------------------------///
	
	UPROPERTY(BlueprintReadOnly)
	TArray<TObjectPtr<ACT_CharacterNPC>> SpawnedNPCArray;

	TArray<TObjectPtr<UCT_SpawningGroupWrapper>> ActiveSpawningGroups;
	TArray<TObjectPtr<UCT_SpawningGroupWrapper>> InactiveSpawningGroups;
	TArray<AActor*> SpawnerObjectArray;
	int SpawnerCheckInCount = 0;
	
};
