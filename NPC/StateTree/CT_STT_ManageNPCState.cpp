// Fill out your copyright notice in the Description page of Project Settings.


#include "CT_STT_ManageNPCState.h"

#include "CT_NPCStateTreeComponent.h"
#include "CaptainToad/NPC/CT_CharacterNPC.h"
#include "CaptainToad/NPC/CT_NPCController.h"
#include "CaptainToad/NPC/Perception/CT_NPCPerceptionComponent.h"

DEFINE_LOG_CATEGORY(LogACT_STTaskManageNPCState);

EStateTreeRunStatus UCT_STT_ManageNPCState::EnterState(FStateTreeExecutionContext& Context, const FStateTreeTransitionResult& Transition)
{
	if (!IsValid(NPCCharacter))
	{
		UE_LOG(LogACT_STTaskManageNPCState, Error, TEXT("The State Tree Task Manage NPC State could not find an NPC Character"));
		return EStateTreeRunStatus::Failed;
	}
	
	if (!IsValid(NPCController))
	{
		UE_LOG(LogACT_STTaskManageNPCState, Error, TEXT("The State Tree Task Manage NPC State could not find an NPC Controller"));
		return EStateTreeRunStatus::Failed;
	}

	UCT_NPCPerceptionComponent* NPCPerceptionComponent = NPCCharacter->GetNPCPerceptionComponent();

	if (!IsValid(NPCPerceptionComponent))
	{
		UE_LOG(LogACT_STTaskManageNPCState, Error, TEXT("NPC Character, %s, broke trying to use State Tree Task Manage NPC State - failed to find Perception Component"), *NPCCharacter->GetName());
		return EStateTreeRunStatus::Failed;
	}

	NPCPerceptionComponent->OnPrimaryTargetStimulusChanged.AddDynamic(this, &UCT_STT_ManageNPCState::UpdateBehaviorState);
		
	return EStateTreeRunStatus::Running;
}

void UCT_STT_ManageNPCState::UpdateBehaviorState(FCTStimulusUpdateResult StimulusUpdateResult)
{
	if (TObjectPtr<UCT_NPCStateTreeComponent> StateTreeComponent = NPCCharacter->GetNPCStateTreeComponent())
	{
		if (StimulusUpdateResult.bShouldUpdateTargetStimulus)
		{
			TargetStimulus = StimulusUpdateResult.NewTargetStimulus;
			StateTreeComponent->SendStateTreeEvent(TargetStimulusIsNewTag);
		}
		
		if (StimulusUpdateResult.NewBehaviorState != NPCController->GetNPCBehaviorState())
		{
			NPCController->SetNPCBehaviorState(StimulusUpdateResult.NewBehaviorState);
			StateTreeComponent->SendStateTreeEvent(BehaviorStateIsNewTag);
		}
	}
}

