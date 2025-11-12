// Fill out your copyright notice in the Description page of Project Settings.


#include "CT_Move_AttributeSet.h"

#include "GameplayEffectExtension.h"
#include "Net/UnrealNetwork.h"

UCT_Move_AttributeSet::UCT_Move_AttributeSet()
{
	// Add gameplay tags here
}

void UCT_Move_AttributeSet::PreAttributeChange(const FGameplayAttribute& Attribute, float& NewValue)
{
	Super::PreAttributeChange(Attribute, NewValue);

	if (Attribute == GetMoveSpeedMaxAttribute() && NewValue < 0)
	{
		NewValue = 0;
	}

	if (Attribute == GetMoveSpeedModifierAttribute() && NewValue < 0)
	{
		NewValue = 0;
	}
	
}

void UCT_Move_AttributeSet::PostGameplayEffectExecute(const FGameplayEffectModCallbackData& Data)
{
	Super::PostGameplayEffectExecute(Data);
}

void UCT_Move_AttributeSet::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME_CONDITION_NOTIFY(UCT_Move_AttributeSet, GravityModifier, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UCT_Move_AttributeSet, MoveSpeedMax, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UCT_Move_AttributeSet, MoveSpeedModifier, COND_None, REPNOTIFY_Always);
}

void UCT_Move_AttributeSet::OnRep_GravityModifier(const FGameplayAttributeData& OldGravityModifier)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UCT_Move_AttributeSet, GravityModifier, OldGravityModifier);
}
void UCT_Move_AttributeSet::OnRep_MoveSpeedMax(const FGameplayAttributeData& OldMoveSpeedMax)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UCT_Move_AttributeSet, MoveSpeedMax, OldMoveSpeedMax);
}
void UCT_Move_AttributeSet::OnRep_MoveSpeedModifier(const FGameplayAttributeData& OldMoveSpeedModifier)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UCT_Move_AttributeSet, MoveSpeedModifier, OldMoveSpeedModifier);
}