// Fill out your copyright notice in the Description page of Project Settings.


#include "CT_AbilityGhostComponent.h"

#include "AbilitySystemComponent.h"
#include "GameplayEffectTypes.h"
#include "CaptainToad/Abilities/CT_AbilitySystemComponent.h"
#include "CaptainToad/Abilities/CT_AbilitySystemHelperComponent.h"
#include "CaptainToad/Abilities/Attributes/CT_Ghost_AttributeSet.h"

void UCT_AbilityGhostComponent::BeginPlay()
{
	Super::BeginPlay();

	// I'm getting the ASC from the Helper Component so that this process will work the same way for the Player and NPCs
	// The NPCs likely won't have the Ghost Attribute Set but they should have the others
	UAbilitySystemComponent* ASC = GetOwner()->GetComponentByClass<UCT_AbilitySystemHelperComponent>()->AbilitySystemComponent;
	if (IsValid(ASC))
	{
		const UCT_Ghost_AttributeSet* GhostAttributeSet = ASC->GetSet<UCT_Ghost_AttributeSet>();
		
		if (GhostAttributeSet && !bBoundDelegate)
		{
			ASC->GetGameplayAttributeValueChangeDelegate(GhostAttributeSet->GetGhostManaAttribute()).AddUObject(this, &UCT_AbilityGhostComponent::GhostManaDelegate);
			ASC->GetGameplayAttributeValueChangeDelegate(GhostAttributeSet->GetGhostHealthAttribute()).AddUObject(this, &UCT_AbilityGhostComponent::GhostHealthDelegate);
			bBoundDelegate = true;
		}
	}
}

void UCT_AbilityGhostComponent::GhostManaDelegate(const FOnAttributeChangeData& Data)
{
	OnGhostManaChange.Broadcast(Data.NewValue, Data.OldValue);
}

void UCT_AbilityGhostComponent::GhostHealthDelegate(const FOnAttributeChangeData& Data)
{
	OnGhostHealthChange.Broadcast(Data.NewValue, Data.OldValue);
}


