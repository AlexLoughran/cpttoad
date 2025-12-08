// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"

#include "CT_DataTypes.generated.h"

class ACT_CameraAnchor;
class ACT_SpawnerVolume;
class ACT_VolumeBase;
class UCT_PlayerCameraDataAsset;
class UCT_SpawningDataAsset;


USTRUCT(BlueprintType)
struct FCTPlayerCameraInfo
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly)
	TObjectPtr<ACT_CameraAnchor> CameraAnchor = nullptr;
	
	UPROPERTY(BlueprintReadOnly)
	TObjectPtr<UCT_PlayerCameraDataAsset> PlayerCameraDataAsset = nullptr;

	UPROPERTY(BlueprintReadOnly)
	TObjectPtr<ACT_VolumeBase> CameraMovementVolume = nullptr;

	UPROPERTY(BlueprintReadOnly)
	TObjectPtr<ACT_VolumeBase> PlayerMovementVolume = nullptr;
};

UENUM(BlueprintType)
enum class ECT_TypeToSpawn : uint8 {
	Object						= 0		UMETA(DisplayName = "Static Object"),
	NPC							= 1		UMETA(DisplayName = "NPC Actor"),
	ECT_Max			= 2		UMETA(Hidden)
};

UENUM(BlueprintType)
enum class ECT_SpawnPositionOptions : uint8 {
	InstanceArray			= 0		UMETA(DisplayName = "Instance Actor Array"),
	InstanceVolume 			= 1		UMETA(DisplayName = "Instance Volume"),
	SpawnerArray			= 2		UMETA(DisplayName = "Spawner Actor Array"),
	SpawnerVolume			= 3		UMETA(DisplayName = "Spawner Volume"),
	ECT_Max					= 4		UMETA(Hidden)
};

UENUM(BlueprintType)
enum class ECT_SpawnTriggerOptions : uint8 {
	BeginPlay				= 0		UMETA(DisplayName = "Begin Play"),
	VolumeCollision 		= 1		UMETA(DisplayName = "Volume Collision"),
	ECT_Max					= 2		UMETA(Hidden)
};

USTRUCT(BlueprintType)
struct FCTSpawnExtent
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly)
	float Radius;

	UPROPERTY(BlueprintReadOnly)
	float HalfHeight;

	FCTSpawnExtent()
	{
		Radius = 0.0f;
		HalfHeight = 0.0f;
	}
	FCTSpawnExtent(float InRadius, float InHalfHeight) : Radius(InRadius), HalfHeight(InHalfHeight){};
};

USTRUCT(BlueprintType)
struct FCTSpawnSpot
{
	GENERATED_BODY()
	
	UPROPERTY(VisibleInstanceOnly)
	int32 SpotID;

	UPROPERTY(VisibleInstanceOnly)
	FTransform SpotTransform;

	UPROPERTY(VisibleInstanceOnly)
	int32 SpotUseCount;

	FCTSpawnSpot()
	{
		SpotID = 0;
		SpotTransform = FTransform(FRotator(0, 0, 0),FVector(0,0,0), FVector(1,1,1));
		SpotUseCount = 0;
	}
	
	FCTSpawnSpot(int32 InPointID, FTransform InTransform)
		: SpotID(InPointID), SpotTransform(InTransform)
	{
		SpotUseCount = 0;
	}
};

USTRUCT(BlueprintType)
struct FCTSpawningGroup
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly)
	ECT_TypeToSpawn TypeToSpawn = ECT_TypeToSpawn::ECT_Max;
	
	UPROPERTY(BlueprintReadOnly)
	ECT_SpawnTriggerOptions TriggerOption = ECT_SpawnTriggerOptions::ECT_Max;

	UPROPERTY(BlueprintReadOnly)
	TObjectPtr<ACT_SpawnerVolume> SpawnTriggerVolume;

	UPROPERTY(BlueprintReadOnly)
	FCTSpawnExtent MaxSpawnExtent;

	UPROPERTY(BlueprintReadOnly)
	ECT_SpawnPositionOptions SpawnPositionSetting = ECT_SpawnPositionOptions::ECT_Max;

	UPROPERTY(BlueprintReadOnly)
	TArray<TObjectPtr<UCT_SpawningDataAsset>> SpawningDataAssets;
	
	UPROPERTY(BlueprintReadOnly)
	TArray<FCTSpawnSpot> SpawnSpots;

	FCTSpawningGroup()
	{
		TriggerOption = ECT_SpawnTriggerOptions::ECT_Max;
		SpawnPositionSetting = ECT_SpawnPositionOptions::ECT_Max;
		MaxSpawnExtent = FCTSpawnExtent();
		SpawningDataAssets.Empty();
		SpawnSpots.Empty();
	}
};

UCLASS(BlueprintType)
class UCT_SpawningGroupWrapper: public UObject
{
	GENERATED_BODY()
public:
	UPROPERTY(BlueprintReadWrite)
	FCTSpawningGroup SpawningGroupStruct;
};


class CAPTAINTOAD_API CT_DataTypes
{

};
