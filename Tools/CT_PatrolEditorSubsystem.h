// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "EditorSubsystem.h"
#include "TickableEditorObject.h"
#include "CaptainToad/Objects/Patrols/CT_PatrolRoute.h"
#include "CT_PatrolEditorSubsystem.generated.h"

class UInstancedStaticMeshComponent;

UCLASS()
class CAPTAINTOAD_API UCT_PatrolEditorSubsystem : public UEditorSubsystem, public FTickableEditorObject
{
	GENERATED_BODY()

public:

	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
	void OnSelectPatrolRoute(ACT_PatrolRoute* Route);
	virtual void Tick(float DeltaTime) override;
	void DrawPatrolRoutePathAndArrows(ACT_PatrolRoute* Route);
	void DrawGeneratedNodeLocationsWhenVolumeBased(ACT_PatrolRoute* Route);
	virtual TStatId GetStatId() const override;
	int CalculateNextRouteNodeIndexForVisuals(int NodeIndex, int LastNodeIndex,
	                                          ECT_PatrolRouteBehavior PatrolRouteBehavior);
	void UpdateDebugLabelPosition();
	virtual bool IsTickable() const override;
	void OnSelectPatrolNode(ACT_PatrolNode* Node);
	void OnSelectEvent(UObject* Object);

protected:
	FString ArrowstrHexWith = TEXT("#FF7DFFFF");
	FColor ArrowColor = FColor::FromHex(ArrowstrHexWith);
	FString LinestrHexWith = TEXT("#B45DFFFF");
	FColor LineColor = FColor::FromHex(LinestrHexWith);

	ACT_PatrolRoute* TargetPatrolRoute;
	ACT_PatrolNode* TargetPatrolNode;
	
	bool bShouldTick = false;
	bool bRelevantRouteSelected = false;
	bool bRelevantNodeSelected = false;
};
