// Fill out your copyright notice in the Description page of Project Settings.


#include "CT_StateTreeTaskBlueprintBase.h"

EStateTreeRunStatus UCT_StateTreeTaskBlueprintBase::EnterState(FStateTreeExecutionContext& Context, const FStateTreeTransitionResult& Transition)
{
	if (!bShouldStateChangeOnReselect && Transition.ChangeType == EStateTreeStateChangeType::Sustained) {
		return EStateTreeRunStatus::Running;
	}

	return Super::EnterState(Context, Transition);
}

void UCT_StateTreeTaskBlueprintBase::ExitState(FStateTreeExecutionContext& Context, const FStateTreeTransitionResult& Transition)
{
	if (!bShouldStateChangeOnReselect && Transition.ChangeType == EStateTreeStateChangeType::Sustained) {
		return;
	}
	
	Super::ExitState(Context, Transition);
}
