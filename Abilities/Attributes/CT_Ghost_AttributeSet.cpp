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
}

void UCT_Ghost_AttributeSet::OnRep_GhostMana(const FGameplayAttributeData& OldGhostMana)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UCT_Ghost_AttributeSet, GhostMana, OldGhostMana);

	FString TestMsg = FString::Printf(TEXT("Something Happened"));
	GEngine->AddOnScreenDebugMessage(INDEX_NONE, 60.0f, FColor::Red, TestMsg);
}

void UCT_Ghost_AttributeSet::OnRep_GhostManaMax(const FGameplayAttributeData& OldGhostManaMax)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UCT_Ghost_AttributeSet, GhostManaMax, OldGhostManaMax);
}

