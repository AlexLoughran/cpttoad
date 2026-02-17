// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Perception/AIPerceptionTypes.h"

#include "CT_DataTypes.generated.h"

class ACT_CameraAnchor;
class ACT_SpawnerVolume;
class ACT_VolumeBase;
class UCT_PlayerCameraDataAsset;
class UCT_SpawningDataAsset;



UENUM(BlueprintType)
enum class ECT_PatrolNodeNPCTask : uint8
{
	Wait						= 0		UMETA(DisplayName = "Wait", ToolTip = "NPC will pause"),
	WalkThrough					= 1		UMETA(DisplayName = "Continue", ToolTip = "The NPC continues moving"),
	FaceDirection				= 2		UMETA(DisplayName = "Turn and Face", Tooltip = "NPC pauses, turns in selected direction"),
	SmartObject					= 3		UMETA(DisplayName = "Use Smart Object", Tooltip = "Not implemented... yet"),
	ECT_Max						= 4		UMETA(DisplayName = "Please set a Task for this Node", Hidden)
};

UENUM(BlueprintType)
enum class ECT_PatrolRouteBehavior : uint8
{
	Loop						= 0		UMETA(DisplayName = "Loop", ToolTip = "After reaching the last node, return to directly to first node"),
	OutAndBack					= 1		UMETA(DisplayName = "Out And Back", ToolTip = "After reaching the last node, reverse path"),
	Random						= 2 	UMETA(DisplayName = "Random Location", ToolTip = "No order, all random"),
	HUB_InOrder					= 3		UMETA(DisplayName = "HUB In Order", ToolTip = "Always return to Start Node after visiting a different node - Follows order of secondary nodes"),
	HUB_Random					= 4		UMETA(DisplayName = "HUB Random", ToolTip = "Always return to Start Node after visiting a different node - Secondary node chosen at random"),
	ECT_Max						= 5 	UMETA(Hidden)
};

UENUM(BlueprintType)
enum class ECT_PatrolRouteType : uint8
{
	Node						= 0		UMETA(DisplayName = "Node Based", ToolTip = "Generates a Patrol Path from a list of Patrol Node Actors"),
	Volume						= 1		UMETA(DisplayName = "Volume Based", ToolTip = "Generates a Patrol Path based on random points within a volume"),
	ECT_Max						= 2 	UMETA(Hidden)
};

USTRUCT(BlueprintType)
struct FCTPatrolNodeNPCTaskDefinition
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, EditInstanceOnly)
	ECT_PatrolNodeNPCTask Task = ECT_PatrolNodeNPCTask::ECT_Max;

	UPROPERTY(BlueprintReadOnly, EditInstanceOnly)
	bool bOverrideMoveSpeed = false;
	
	UPROPERTY(BlueprintReadOnly, EditInstanceOnly, meta = (EditCondition = bOverrideMoveSpeed, EditConditionHides, Units="cm/s", ClampMin="0.0", UIMin="0.0", ToolTip="From this node to the next, how fast should NPC move"))
	float TravelSpeedOverride = 0.0f;

	UPROPERTY(BlueprintReadOnly, EditInstanceOnly, meta = (EditCondition = "Task == ECT_PatrolNodeNPCTask::Wait || Task == ECT_PatrolNodeNPCTask::FaceDirection", EditConditionHides, Units="s", ClampMin="0.0", UIMin="0.0", ToolTip="Seconds that NPC will remain at this Node; does not affect Smart Object"))
	float TotalWaitTime = 0.0f;

	UPROPERTY(BlueprintReadOnly, EditInstanceOnly, meta = (EditCondition = "Task == ECT_PatrolNodeNPCTask::FaceDirection", EditConditionHides, ClampMin="0.0", UIMin="0.0", ToolTip="Aligned with Rotation of Node - 0 is straight on, 90 is to the Right, etc"))
	TArray<int> FaceDirectionAngles = {0};

	UPROPERTY(BlueprintReadOnly, EditInstanceOnly, meta = (EditCondition = "Task == ECT_PatrolNodeNPCTask::SmartObject", EditConditionHides, ToolTip="Smart Object that NPC should attempt to use"))
	TObjectPtr<AActor> SmartObject = nullptr;

	UPROPERTY(BlueprintReadOnly)
	FTransform NodeTransform;
};

USTRUCT(BlueprintType)
struct FCTPerceptionStimulus
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly)
	FAIStimulus Stimulus;
	
	UPROPERTY(BlueprintReadOnly)
	TObjectPtr<AActor> SourceActor = nullptr;

	UPROPERTY(BlueprintReadOnly)
	bool bNewStimulus = true;

	FCTPerceptionStimulus()
	{
		Stimulus = FAIStimulus();
		SourceActor = nullptr;
		bNewStimulus = false;
	}

	FCTPerceptionStimulus(FAIStimulus Stimulus, TObjectPtr<AActor> SourceActor, bool bNewStimulus){};
};


UENUM(BlueprintType)
enum class ECT_NPCBehaviorState : uint8 {
	Neutral						= 0		UMETA(DisplayName = "Neutral"),
	Suspicious					= 1		UMETA(DisplayName = "Suspicious"),
	Afraid						= 2		UMETA(DisplayName = "Afraid"),
	ECT_Max						= 3		UMETA(Hidden)
};

USTRUCT(Blueprintable)
struct FCTStimulusUpdateResult
{
	GENERATED_BODY()

	UPROPERTY()
	FCTPerceptionStimulus NewTargetStimulus;

	UPROPERTY()
	ECT_NPCBehaviorState NewBehaviorState;

	UPROPERTY()
	bool bShouldUpdateTargetStimulus;

	UPROPERTY()
	bool bShouldUpdateTargetActor;

	FCTStimulusUpdateResult()
	{
		NewTargetStimulus = FCTPerceptionStimulus();
		NewBehaviorState = ECT_NPCBehaviorState::ECT_Max;
		bShouldUpdateTargetStimulus = false;
		bShouldUpdateTargetActor = false;
	}

	FCTStimulusUpdateResult(FCTPerceptionStimulus NewTargetStimulus, ECT_NPCBehaviorState NewBehaviorState, bool bShouldUpdateTargetStimulus, bool bShouldUpdateTargetActor){};
};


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
