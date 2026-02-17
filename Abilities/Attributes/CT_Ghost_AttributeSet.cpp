// Fill out your copyright notice in the Description page of Project Settings.

#include "CT_Ghost_AttributeSet.h"

#include "GameplayEffect.h"
#include "GameplayEffectExtension.h"
#include "Net/UnrealNetwork.h"

UCT_Ghost_AttributeSet::UCT_Ghost_AttributeSet()
{
	// Add relevant tags
}

void UCT_Ghost_AttributeSet::PreAttributeChange(const FGameplayAttribute& Attribute, float& NewValue)
{
	Super::PreAttributeChange(Attribute, NewValue);

	if (Attribute == GetGhostManaAttribute())
	{
	 	NewValue = (FMath::Clamp<float>(NewValue,0,GetGhostManaMax()));
	}

	if (Attribute == GetGhostHealthAttribute())
	{
		NewValue = (FMath::Clamp<float>(NewValue,0,GetGhostHealthMax()));
	}
}

void UCT_Ghost_AttributeSet::PostGameplayEffectExecute(const FGameplayEffectModCallbackData& Data)
{
	Super::PostGameplayEffectExecute(Data);
}

void UCT_Ghost_AttributeSet::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME_CONDITION_NOTIFY(UCT_Ghost_AttributeSet, GhostMana, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UCT_Ghost_AttributeSet, GhostManaMax, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UCT_Ghost_AttributeSet, GhostHealth, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UCT_Ghost_AttributeSet, GhostHealthMax, COND_None, REPNOTIFY_Always);
}

void UCT_Ghost_AttributeSet::OnRep_GhostMana(const FGameplayAttributeData& OldGhostMana)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UCT_Ghost_AttributeSet, GhostMana, OldGhostMana);
}

void UCT_Ghost_AttributeSet::OnRep_GhostManaMax(const FGameplayAttributeData& OldGhostManaMax)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UCT_Ghost_AttributeSet, GhostManaMax, OldGhostManaMax);
}

void UCT_Ghost_AttributeSet::OnRep_GhostHealth(const FGameplayAttributeData& OldGhostHealth)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UCT_Ghost_AttributeSet, GhostHealth, OldGhostHealth);
}

void UCT_Ghost_AttributeSet::OnRep_GhostHealthMax(const FGameplayAttributeData& OldGhostHealthMax)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UCT_Ghost_AttributeSet, GhostHealthMax, OldGhostHealthMax);
}