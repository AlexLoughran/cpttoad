// Fill out your copyright notice in the Description page of Project Settings.


#include "CT_PatrolNode.h"

#include "CT_PatrolRoute.h"
#include "CaptainToad/Tools/CT_DebugEditorString.h"
#include "Components/ArrowComponent.h"
#include "Components/BillboardComponent.h"

DEFINE_LOG_CATEGORY(LogNPCPatrolNode);

ACT_PatrolNode::ACT_PatrolNode()
{
	AActor::SetActorHiddenInGame(true);
	bNetLoadOnClient = true;
	
	EditorIcon = CreateDefaultSubobject<UBillboardComponent>(TEXT("EditorIcon"));
	RootComponent = EditorIcon;

	DebugStringComponent = CreateDefaultSubobject<UCT_DebugEditorString>(TEXT("DebugString"));
	DebugStringComponent->SetupAttachment(RootComponent);
	DebugStringComponent->AddRelativeLocation(FVector(0,0,50.0f),false);

#if WITH_EDITORONLY_DATA

	static ConstructorHelpers::FObjectFinder<UTexture2D> IconTexture(TEXT("/Game/Texture/Icons/PatrolIcons/T_PatrolNodeIcon.T_PatrolNodeIcon"));

	if (IconTexture.Succeeded())
	{
		EditorIcon->Sprite = IconTexture.Object;
		EditorIcon->bIsScreenSizeScaled = true; 
		EditorIcon->SetEditorScale(0.6f);
	}
	
	ForwardArrow = CreateDefaultSubobject<UArrowComponent>(TEXT("ForwardArrow"));
	ForwardArrow->SetupAttachment(RootComponent);
	ForwardArrow->SetRelativeRotation(FRotator(0.f,0.f,0.f));
	ForwardArrow->ArrowLength = 35.0f;
	ForwardArrow->ArrowSize = 0.2f; // This is a relative value (Unreal, why are you like this? DebugDrawDirectionArrow() uses a flat value for the same exact thing.)
	ForwardArrow->ArrowColor = FColor::Cyan;
	ForwardArrow->SetHiddenInGame(true);
	
#endif


}

bool ACT_PatrolNode::ValidatePatrolNodeTaskData()
{
	if (PatrolNodeTask.Task == ECT_PatrolNodeNPCTask::ECT_Max)
	{
		UE_LOG(LogNPCPatrolNode, Error, TEXT("Patrol Node, %s, has an invalid Task"), *GetName());
		return false;
	}
	if (PatrolNodeTask.Task == ECT_PatrolNodeNPCTask::Wait && PatrolNodeTask.TotalWaitTime <= 0.0f)
	{
		UE_LOG(LogNPCPatrolNode, Error, TEXT("Patrol Node, %s, has a Wait Task with an invalid Wait Time"), *GetName());
		return false;
	}
	if (PatrolNodeTask.Task == ECT_PatrolNodeNPCTask::SmartObject && PatrolNodeTask.SmartObject == nullptr)
	{
		UE_LOG(LogNPCPatrolNode, Error, TEXT("Patrol Node, %s, has a Smart Object Task without a valid Smart Object"), *GetName());
		return false;
	}
	if (PatrolNodeTask.Task == ECT_PatrolNodeNPCTask::FaceDirection && PatrolNodeTask.FaceDirectionAngles.Num() <= 0)
	{
		UE_LOG(LogNPCPatrolNode, Error, TEXT("Patrol Node, %s, has Face Direction Task without any defined angles"), *GetName());
		return false;
	}
	if (PatrolNodeTask.bOverrideMoveSpeed && PatrolNodeTask.TravelSpeedOverride <= 0.0f)
	{
		UE_LOG(LogNPCPatrolNode, Error, TEXT("Patrol Node, %s, has an Travel Speed setting"), *GetName());
		return false;
	}
	
	return true;
}

void ACT_PatrolNode::RefreshOwningPatrol()
{
	TArray<ACT_PatrolRoute*> RoutesToRemove;
	
	for (ACT_PatrolRoute* Patrol : OwningPatrolRoutes)
	{
		if (!IsValid(Patrol))
		{
			continue;
		}

		bool bRouteDoesNotUseThisNode = true;

		for (FCTPatrolNodeActorDefinition& NodeActorDefinition : Patrol->PatrolNodesInput)
		{
			if (NodeActorDefinition.PatrolNode == this)
			{
				bRouteDoesNotUseThisNode = false;
				break; 
			}
		}

		if (bRouteDoesNotUseThisNode)
		{
			RoutesToRemove.AddUnique(Patrol);
		}
	}
	
	for (ACT_PatrolRoute* Patrol : RoutesToRemove)
	{
		OwningPatrolRoutes.Remove(Patrol);
	}
}

void ACT_PatrolNode::RefreshDebugText()
{
	if (IsValid(DebugStringComponent))
	{
		DebugStringComponent->CreateDebugSceneProxy();
	}
}

void ACT_PatrolNode::AddPatrolRouteAsOwner(ACT_PatrolRoute* Route)
{
	if (!IsValid(Route))
	{
		return;
	}
	OwningPatrolRoutes.AddUnique(Route);
}


