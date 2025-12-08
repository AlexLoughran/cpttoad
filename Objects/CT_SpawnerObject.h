// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CaptainToad/Data/CT_DataTypes.h"
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"

#include "CT_SpawnerObject.generated.h"

class UCT_SpawningDataAsset;
class UCT_DataTypes;
class ACT_AreaVolume;

DECLARE_LOG_CATEGORY_EXTERN(LogSpawnerObject, Log, All);

//Only used within the spawner object class so that we can build randomness into spawn locations and the like
USTRUCT(BlueprintType, meta=(ShowOnlyInnerProperties))
struct FCTSpawnerObjectConfigInstance
{
	GENERATED_BODY()
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	TObjectPtr<UCT_SpawningDataAsset> SpawnDataAsset;

	UPROPERTY(BlueprintReadWrite, EditAnywhere, meta=(MakeStructureDefaultValue = "ECT_SpawnPositionOptions::ECT_Max"))
	ECT_SpawnPositionOptions SpawnPositionSetting = ECT_SpawnPositionOptions::ECT_Max;

	UPROPERTY(BlueprintReadWrite, EditInstanceOnly)
	TArray<TObjectPtr<AActor>> InstanceLocationArray;

	UPROPERTY(BlueprintReadWrite, EditInstanceOnly)
	TObjectPtr<ACT_AreaVolume> InstanceLocationVolume;

	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	int32 SpawnAmount = 1;
};

USTRUCT(BlueprintType)
struct FCTSpawnLocationStorage
{
	GENERATED_BODY()
	
	UPROPERTY(BlueprintReadWrite, EditInstanceOnly)
	TArray<TObjectPtr<AActor>> LocationArray;

	UPROPERTY(BlueprintReadWrite, EditInstanceOnly)
	TObjectPtr<ACT_AreaVolume> LocationVolume;

	FCTSpawnLocationStorage()
	{
		LocationArray.Empty();
		LocationVolume = nullptr;
	}
	FCTSpawnLocationStorage(TArray<TObjectPtr<AActor>> LocationArray, TObjectPtr<ACT_AreaVolume> LocationVolume)
		: LocationArray(LocationArray), LocationVolume(LocationVolume) {}
	
};


UCLASS()
class CAPTAINTOAD_API ACT_SpawnerObject : public AActor
{
	GENERATED_BODY()

public:
	// Functions -----------------------------------------------------------------------------------------------///
	virtual void BeginPlay() override;

	// Real
	bool ValidateSelf();
	bool ValidateSpawnerObjectConfigInstance(const FCTSpawnerObjectConfigInstance& SpawnerConfig);
	void SetMaxEntitySize(const FCTSpawnerObjectConfigInstance& SpawnerConfig, FCTSpawnExtent& CurrentMaxEntitySize);
	UCT_SpawningGroupWrapper* BuildSpawnGroupFromPointer(UCT_SpawningGroupWrapper* GroupWrapper, const FCTSpawnerObjectConfigInstance& SpawnerConfig);
	bool CalculateSpawnSpotsFromActorArray(FCTSpawningGroup& SpawningGroup, TArray<TObjectPtr<AActor>>& ActorArray);
	bool CalculateSpawnSpotsFromVolume(FCTSpawningGroup& SpawningGroup, ACT_AreaVolume* Volume);
	void SetSpawnGroupsMap();
	void SetSpawnSpots(UCT_SpawningGroupWrapper* SpawningGroupWrapper);
	
	

	// Properties -----------------------------------------------------------------------------------------------///

	UPROPERTY(BlueprintReadOnly, EditInstanceOnly, Category = "Trigger Settings")
	ECT_SpawnTriggerOptions TriggerOption = ECT_SpawnTriggerOptions::ECT_Max;

	UPROPERTY(BlueprintReadOnly, EditInstanceOnly, Category = "Trigger Settings", meta = (EditCondition = "TriggerOption == ECT_SpawnTriggerOptions::VolumeCollision", EditConditionHides))
	TObjectPtr<ACT_SpawnerVolume> SpawnTriggerVolume;
	
	UPROPERTY(BlueprintReadOnly, EditInstanceOnly, Category = "Spawner Settings")
	TArray<FCTSpawnerObjectConfigInstance> SpawnerObjectConfigs;
	
	UPROPERTY(BlueprintReadOnly, EditInstanceOnly, Category = "Spawner Settings")
	TArray<TObjectPtr<AActor>> SpawnerLocationArray;

	UPROPERTY(BlueprintReadOnly, EditInstanceOnly, Category = "Spawner Settings")
	TObjectPtr<ACT_AreaVolume> SpawnerLocationVolume;
	
	//UPROPERTY()
	//TArray<FCTSpawningGroup> SpawningGroups;

	UPROPERTY()
	TArray<TObjectPtr<UCT_SpawningGroupWrapper>> SpawningGroups;

	UPROPERTY()
	TArray<FCTSpawnLocationStorage> SpawnLocationStorageArray;

	UPROPERTY()
	TMap<UCT_SpawningGroupWrapper*, FCTSpawnLocationStorage> SpawningGroupsMap;

	const float MIN_VOLUME_EXTENT = 100.0f;
	const float RADIUS_BUFFER = 2.0f;
};
