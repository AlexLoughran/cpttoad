// Fill out your copyright notice in the Description page of Project Settings.


#include "CT_Health_AttributeSet.h"

#include "GameplayEffect.h"
#include "GameplayEffectExtension.h"
#include "Net/UnrealNetwork.h"

UCT_Health_AttributeSet::UCT_Health_AttributeSet()
{
	// Add relevant tags
}

void UCT_Health_AttributeSet::PreAttributeChange(const FGameplayAttribute& Attribute, float& NewValue)
{
	Super::PreAttributeChange(Attribute, NewValue);

	if (Attribute == GetHealthAttribute())
	{
		NewValue = (FMath::Clamp<float>(NewValue,0,GetHealthMax()));
	}
}

void UCT_Health_AttributeSet::PostGameplayEffectExecute(const FGameplayEffectModCallbackData& Data)
{
	Super::PostGameplayEffectExecute(Data);
}

void UCT_Health_AttributeSet::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME_CONDITION_NOTIFY(UCT_Health_AttributeSet, Health, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UCT_Health_AttributeSet, HealthMax, COND_None, REPNOTIFY_Always);
}

void UCT_Health_AttributeSet::OnRep_Health(const FGameplayAttributeData& OldHealth)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UCT_Health_AttributeSet, Health, OldHealth);
}

void UCT_Health_AttributeSet::OnRep_HealthMax(const FGameplayAttributeData& OldHealthMax)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UCT_Health_AttributeSet, HealthMax, OldHealthMax);
}
