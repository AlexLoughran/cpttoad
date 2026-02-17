// Fill out your copyright notice in the Description page of Project Settings.


#include "CT_NPCPatrolSTComponentSchema.h"

#include "BrainComponent.h"
#include "StateTreeExecutionContext.h"
#include "CaptainToad/NPC/NPCComponents/CT_PatrolComponent.h"

UCT_NPCPatrolSTComponentSchema::UCT_NPCPatrolSTComponentSchema(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
	, PatrolComponentClass(UCT_PatrolComponent::StaticClass())
{
	ContextDataDescs.Emplace(
		PatrolComponentContextName,
		PatrolComponentClass.Get(),
		FGuid(0x7B2A9E14,0xC940BD63,0x1F8E52A7, 0x6D310FB2)
	);
}

void UCT_NPCPatrolSTComponentSchema::PostLoad()
{
	Super::PostLoad();
	ContextDataDescs.Last().Struct = PatrolComponentClass.Get();
}

bool UCT_NPCPatrolSTComponentSchema::SetContextRequirements(UBrainComponent& BrainComponent, FStateTreeExecutionContext& Context, bool bLogErrors) const
{
	APawn* Pawn = Cast<APawn>(BrainComponent.GetOwner());
	if (!IsValid(Pawn))
	{
		return false;
	}

	UCT_PatrolComponent* PatrolComponent = Pawn->FindComponentByClass<UCT_PatrolComponent>();

	if (!IsValid(PatrolComponent))
	{
		return false;
	}
	
	bool bSetContextSucceeded = Context.SetContextDataByName(PatrolComponentContextName, FStateTreeDataView(PatrolComponent));
	
	return Super::SetContextRequirements(BrainComponent, Context, bLogErrors) && bSetContextSucceeded;
}

#if WITH_EDITOR
void UCT_NPCPatrolSTComponentSchema::PostEditChangeChainProperty(FPropertyChangedChainEvent& PropertyChangedEvent)
{
	Super::PostEditChangeChainProperty(PropertyChangedEvent);
 
	if (FProperty* Property = PropertyChangedEvent.Property)
	{
		if (Property->GetOwnerClass() == UCT_NPCPatrolSTComponentSchema::StaticClass()
			&& Property->GetFName() == GET_MEMBER_NAME_CHECKED(UCT_NPCPatrolSTComponentSchema, PatrolComponentClass))
		{
			for (FStateTreeExternalDataDesc Desc : ContextDataDescs)
			{
				if (Desc.Name == PatrolComponentContextName)
				{
					Desc.Struct = PatrolComponentClass.Get();
					break;
				}
			}
		}
	}
}
#endif // WITH_EDITOR