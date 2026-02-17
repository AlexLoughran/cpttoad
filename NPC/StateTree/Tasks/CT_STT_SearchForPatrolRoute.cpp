// Fill out your copyright notice in the Description page of Project Settings.


#include "CT_STT_SearchForPatrolRoute.h"

#include "CaptainToad/NPC/NPCComponents/CT_PatrolComponent.h"
#include "CaptainToad/NPC/StateTree/CT_STT_ManageNPCState.h"

DEFINE_LOG_CATEGORY(LogSTTSearchForPatrolRoute);

EStateTreeRunStatus UCT_STT_SearchForPatrolRoute::EnterState(FStateTreeExecutionContext& Context, const FStateTreeTransitionResult& Transition)
{
	if (!IsValid(PatrolComponent))
	{
		UE_LOG(LogSTTSearchForPatrolRoute, Error, TEXT("The State Tree Task Search For Patrol Route could not find an a Valid Patrol Component"));
		return EStateTreeRunStatus::Failed;
	}
	
	//PatrolComponent->OnPatrolRouteSearchFinishedDelegate.AddDynamic(this, &UCT_STT_SearchForPatrolRoute::PatrolRouteSearchResults);
	PatrolComponent->UpdatePatrolRouteStatus();
		
	return EStateTreeRunStatus::Running;
}

EStateTreeRunStatus UCT_STT_SearchForPatrolRoute::Tick(FStateTreeExecutionContext& Context, const float DeltaTime) 
{
	if (PatrolComponent->bSearchIsComplete && PatrolComponent->bPatrolExistsWithinRange)
	{
		return EStateTreeRunStatus::Succeeded;
	}

	if (PatrolComponent->bSearchIsComplete && (!PatrolComponent->bPatrolExistsWithinRange))
	{
		return EStateTreeRunStatus::Failed;
	}
	
	return EStateTreeRunStatus::Running;
}

