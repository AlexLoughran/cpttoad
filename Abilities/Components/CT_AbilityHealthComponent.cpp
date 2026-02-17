// Fill out your copyright notice in the Description page of Project Settings.


#include "CT_AbilityHealthComponent.h"

#include "AbilitySystemComponent.h"
#include "GameplayEffectTypes.h"
#include "CaptainToad/Abilities/CT_AbilitySystemComponent.h"
#include "CaptainToad/Abilities/CT_AbilitySystemHelperComponent.h"
#include "CaptainToad/Abilities/Attributes/CT_Health_AttributeSet.h"


void UCT_AbilityHealthComponent::BeginPlay()
{
	Super::BeginPlay();

	// I'm getting the ASC from the Helper Component so that this process will work the same way for the Player and NPCs
	UAbilitySystemComponent* ASC = GetOwner()->GetComponentByClass<UCT_AbilitySystemHelperComponent>()->AbilitySystemComponent;
	if (IsValid(ASC))
	{
		const UCT_Health_AttributeSet* HealthAttributeSet = ASC->GetSet<UCT_Health_AttributeSet>();
		
		if (HealthAttributeSet && !bBoundDelegate)
		{
			ASC->GetGameplayAttributeValueChangeDelegate(HealthAttributeSet->GetHealthAttribute()).AddUObject(this, &UCT_AbilityHealthComponent::HealthDelegate);
			bBoundDelegate = true;
		}
	}
}

void UCT_AbilityHealthComponent::HealthDelegate(const FOnAttributeChangeData& Data)
{
	OnHealthChange.Broadcast(Data.NewValue, Data.OldValue);
}



