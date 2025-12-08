// Fill out your copyright notice in the Description page of Project Settings.


#include "CT_NPCStateTreeComponentSchema.h"

#include "BrainComponent.h"
#include "StateTreeExecutionContext.h"
#include "CaptainToad/NPC/CT_NPCController.h"
#include "Conditions/StateTreeAIConditionBase.h"
#include "Tasks/AITask.h"
#include "Tasks/StateTreeAITask.h"


UCT_NPCStateTreeComponentSchema::UCT_NPCStateTreeComponentSchema(const FObjectInitializer& ObjectInitializer)
	: AIControllerClass(ACT_NPCController::StaticClass())
	
{
	check(ContextDataDescs.Num() == 1 && ContextDataDescs[0].Struct == AActor::StaticClass());

	// Make the Actor a pawn by default so it binds to the controlled pawn instead of the AIController.
	ContextActorClass = APawn::StaticClass();
	ContextDataDescs[0].Struct = ContextActorClass.Get();
	ContextDataDescs.Emplace(TEXT("AIController"), AIControllerClass.Get(), FGuid(0x4A2F1C9B, 0xD7E08531, 0x9B6C4F2A, 0x123ABC45));
}

void UCT_NPCStateTreeComponentSchema::PostLoad()
{
	Super::PostLoad();
	ContextDataDescs[1].Struct = AIControllerClass.Get();
}

bool UCT_NPCStateTreeComponentSchema::IsStructAllowed(const UScriptStruct* InScriptStruct) const
{
	return Super::IsStructAllowed(InScriptStruct)
		|| InScriptStruct->IsChildOf(FStateTreeAITaskBase::StaticStruct())
		|| InScriptStruct->IsChildOf(FStateTreeAIConditionBase::StaticStruct());
}

bool UCT_NPCStateTreeComponentSchema::SetContextRequirements(UBrainComponent& BrainComponent, FStateTreeExecutionContext& Context, bool bLogErrors /*= false*/) const
{
	if (!Context.IsValid() || !IsValid(Context.GetStateTree()) || !IsValid(Context.GetStateTree()->GetSchema()))
	{
		return false;
	}

	ACT_NPCController* OwnerController = Cast<ACT_NPCController>(BrainComponent.GetAIOwner());
	if (!OwnerController)
	{
		/// Fall back to Actor's Controller
		OwnerController = Cast<ACT_NPCController>(UAITask::GetAIControllerForActor(BrainComponent.GetOwner()));
	}

	const FName AIControllerName(TEXT("AIController"));
	Context.SetContextDataByName(AIControllerName, FStateTreeDataView(OwnerController));
	
	return Super::SetContextRequirements(BrainComponent, Context, bLogErrors);
}

#if WITH_EDITOR
void UCT_NPCStateTreeComponentSchema::PostEditChangeChainProperty(FPropertyChangedChainEvent& PropertyChangedEvent)
{
	Super::PostEditChangeChainProperty(PropertyChangedEvent);

	if (FProperty* Property = PropertyChangedEvent.Property)
	{
		if (Property->GetOwnerClass() == UCT_NPCStateTreeComponentSchema::StaticClass()
			&& Property->GetFName() == GET_MEMBER_NAME_CHECKED(UCT_NPCStateTreeComponentSchema, AIControllerClass))
		{
			ContextDataDescs[1].Struct = AIControllerClass.Get();
		}
	}
}
#endif // WITH_EDITOR