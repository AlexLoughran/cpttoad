// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CaptainToad/Data/CT_DataTypes.h"
#include "GameplayTagContainer.h"
#include "GameFramework/Actor.h"

#include "CT_PatrolRoute.generated.h"

DECLARE_LOG_CATEGORY_EXTERN(LogNPCPatrolRoute, Log, All);

class ACT_PatrolNode;
class ACT_AreaVolume;
class UBillboardComponent;

USTRUCT(BlueprintType)
struct FCTPatrolNodeActorDefinition
{
	GENERATED_BODY();

	UPROPERTY(EditInstanceOnly, BlueprintReadWrite)
	TObjectPtr<ACT_PatrolNode> PatrolNode;

	// Used to store node's location so that we don't need to keep references to the nodes during Gameplay 
	UPROPERTY()
	FTransform NodeTransform;
};

UCLASS(HideCategories = (Rendering, HLOD, Replication, Physics, Collision, Networking, Input, Actor, WorldPartition, LevelInstance, Cooking, DataLayers))
class CAPTAINTOAD_API ACT_PatrolRoute : public AActor
{
	GENERATED_BODY()

	friend class UCT_PatrolEditorSubsystem;
	
// Functions --------------------------------------------------------------------------------------------------///
public:	
	ACT_PatrolRoute();
	virtual void BeginPlay() override;
	void GeneratePatrolRouteInformationPatrolPath();
	int GetClosestPatrolNodeIndex(FVector ActorLocation);
	void NPCEnteringPatrol();
	void NPCExitingPatrol();
	void UpdatePatrolNodeConnection();
	
	UFUNCTION(CallInEditor, Category = "Patrol Actions")
	void SelectPatrolNodes();

	// Forces an update to the Patrol Route Info 
	UFUNCTION(CallInEditor, Category = "Patrol Actions")
	void UpdatePatrolInfo();
	
	UFUNCTION(CallInEditor, Category = "Patrol Actions", meta = (EditCondition = "PatrolRouteType == ECT_PatrolRouteType::Volume", EditConditionHides))
	void VolumeNodesCycle();

	void OnSelectEvent(UObject* SelectedObject);

	// Properties ---------------------------------------------------------------------------------------------------///
	
	UPROPERTY(EditInstanceOnly, BlueprintReadOnly)
	ECT_PatrolRouteType PatrolRouteType = ECT_PatrolRouteType::ECT_Max;

	UPROPERTY(EditInstanceOnly, BlueprintReadOnly)
	ECT_PatrolRouteBehavior PatrolRouteBehavior = ECT_PatrolRouteBehavior::ECT_Max;

	UPROPERTY(EditInstanceOnly, BlueprintReadOnly,  meta = (ClampMin = -1, ToolTip="If, -1, no limit on occupants."))
	int MaxOccupants = -1;
	
	UPROPERTY(EditInstanceOnly, BlueprintReadOnly, meta = (EditCondition = "PatrolRouteType == ECT_PatrolRouteType::Node", EditConditionHides))
	TArray<FCTPatrolNodeActorDefinition> PatrolNodesInput;
	
	// Not compatible with Node Tasks other than 'Walk through'
	UPROPERTY(EditInstanceOnly, BlueprintReadOnly, meta = (EditCondition = "PatrolRouteType == ECT_PatrolRouteType::Volume", EditConditionHides))
	TObjectPtr<ACT_AreaVolume> PatrolVolume;
	
	UPROPERTY(EditInstanceOnly, BlueprintReadOnly, meta = (ClampMin = 1, EditCondition = "PatrolRouteType == ECT_PatrolRouteType::Volume", EditConditionHides))
	int NodeCountWithinVolume;

	UPROPERTY(EditInstanceOnly, BlueprintReadOnly, meta = (ClampMin = 1, EditCondition = "PatrolRouteType == ECT_PatrolRouteType::Volume", EditConditionHides))
	float MinDistanceBetweenNodes;

	UPROPERTY(EditDefaultsOnly)
	UBillboardComponent* EditorIcon;
	
	UPROPERTY(BlueprintReadOnly)
	TArray<FCTPatrolNodeNPCTaskDefinition> PatrolRouteInformation;

protected:
	// Functions --------------------------------------------------------------------------------------------------///
	bool ValidatePatrolRouteData();
	TArray<FVector> GeneratePoissonPoints2D(float MinDistance, int32 NumOfPointsToGenerate);
	bool IsPointInsideRotatedBox(FVector Point);
	

	// Properties ---------------------------------------------------------------------------------------------------///
	TArray<FVector> VolumePoints;
	int CurrentOccupancy = 0;
	bool bIsValidPatrolRoute = false;
	float MIN_VOLUME_EXTENT = 75.0f;
	
	FGameplayTag ValidTag;
	FGameplayTag InvalidTag;
	FGameplayTag VacancyTag;
	FGameplayTag NoVacancyTag;

// Editor Visualization Data and Functions
// Trying to keep the Visualization logic secluded to PatrolEditorSubsystem and away from the actual 'functional logic'
#if WITH_EDITORONLY_DATA
	bool bRelevantActorSelected = false;
	bool bOtherActorSelected = false; 
	
#endif
};
