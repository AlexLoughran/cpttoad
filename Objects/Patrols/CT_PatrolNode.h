// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CT_PatrolRoute.h"
#include "CaptainToad/Data/CT_DataTypes.h"
#include "GameFramework/Actor.h"
#include "CT_PatrolNode.generated.h"

class UArrowComponent;
class UBillboardComponent;
class UCT_DebugEditorString;

DECLARE_LOG_CATEGORY_EXTERN(LogNPCPatrolNode, Log, All)

UCLASS(Blueprintable, AutoExpandCategories="Patrol Node", HideCategories = (Rendering, HLOD, Replication, Physics, Collision, Networking, Input, Actor, WorldPartition, LevelInstance, Cooking, DataLayers))
class CAPTAINTOAD_API ACT_PatrolNode : public AActor
{
	GENERATED_BODY()

	friend class ACT_PatrolRoute;
	friend class UCT_PatrolEditorSubsystem;

public:
// Functions --------------------------------------------------------------------------------------------------///
	ACT_PatrolNode();

	UFUNCTION(BlueprintCallable)
	bool ValidatePatrolNodeTaskData();

	UFUNCTION(CallInEditor, Category = "Node Actions")
	void RefreshOwningPatrol();

	UFUNCTION(CallInEditor, Category = "Node Actions")
	void RefreshDebugText();

	// Properties --------------------------------------------------------------------------------------------------///
	UPROPERTY(EditDefaultsOnly)
	UBillboardComponent* EditorIcon;
	
	UPROPERTY(EditInstanceOnly, meta=(ShowOnlyInnerProperties, category="Patrol Node"))
	FCTPatrolNodeNPCTaskDefinition PatrolNodeTask;

	UPROPERTY(EditDefaultsOnly)
	UCT_DebugEditorString* DebugStringComponent;
	
#if WITH_EDITORONLY_DATA
	// Keep track of the Routes that use each Node
	void AddPatrolRouteAsOwner(ACT_PatrolRoute* Route);
	
	UPROPERTY()
	TArray<ACT_PatrolRoute*> OwningPatrolRoutes;
	
	UArrowComponent* ForwardArrow;
#endif
	
};
