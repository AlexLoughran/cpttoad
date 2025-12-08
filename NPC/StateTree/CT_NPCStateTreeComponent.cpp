// Fill out your copyright notice in the Description page of Project Settings.


#include "CT_NPCStateTreeComponent.h"

#include "CT_NPCStateTreeComponentSchema.h"
#include "StateTree.h"
#include "StateTreeExecutionContext.h"


TSubclassOf<UStateTreeSchema> UCT_NPCStateTreeComponent::GetSchema() const
{
	if (const UStateTree* ST = GetStateTree())
	{
		return ST->GetSchema()->GetClass();
	}

	return nullptr;
}

bool UCT_NPCStateTreeComponent::SetContextRequirements(FStateTreeExecutionContext& Context, bool bLogErrors /*= false*/)
{
	Context.SetCollectExternalDataCallback(FOnCollectStateTreeExternalData::CreateUObject(this, &UCT_NPCStateTreeComponent::CollectExternalData));
 
	const UStateTree* StateTreeAsset = GetStateTree();
	const UStateTreeSchema* Schema = StateTreeAsset->GetSchema();
	const UCT_NPCStateTreeComponentSchema* CustomSchema = Cast<UCT_NPCStateTreeComponentSchema>(Schema);
	
	return CustomSchema->SetContextRequirements(*this, Context, bLogErrors);
}

void UCT_NPCStateTreeComponent::BeginPlay()
{
	Super::BeginPlay();
	
	SetStartLogicAutomatically(false);
}

void UCT_NPCStateTreeComponent::SetStateTreeWithRestart(UStateTree* InStateTree)
{
	bool bShouldRestartLogic = false;
	
	if (const UStateTree* ActiveStateTree = StateTreeRef.GetStateTree())
	{
		FStateTreeReadOnlyExecutionContext Context(GetOwner(), ActiveStateTree, InstanceData);
		if (Context.GetStateTreeRunStatus() == EStateTreeRunStatus::Running)
		{
			StopLogic("State Tree Changed");
			bShouldRestartLogic = true;
		}
	}

	StateTreeRef.SetStateTree(InStateTree);

	if (StateTreeRef.GetStateTree() != nullptr)
	{
		TValueOrError<void, FString> ValidResult = HasValidStateTreeReference();
		if (ValidResult.HasError())
		{
			StateTreeRef = FStateTreeReference();
		}
		else if (bShouldRestartLogic)
		{
			StartLogic();
		}
	}
}