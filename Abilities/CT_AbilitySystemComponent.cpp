// Fill out your copyright notice in the Description page of Project Settings.


#include "CT_AbilitySystemComponent.h"

#include "CaptainToad/Abilities/Attributes/CT_Ghost_AttributeSet.h"


UCT_AbilitySystemComponent::UCT_AbilitySystemComponent()
{
	SetIsReplicated(true);
}


FGameplayAbilitySpecHandle UCT_AbilitySystemComponent::FindAbilitySpecHandleForClass(TSubclassOf<UGameplayAbility> AbilityClass, UObject* OptionalSourceObject)
{
	// scope lock required when iterating over abilities
	ABILITYLIST_SCOPE_LOCK();
	for (FGameplayAbilitySpec& Spec : ActivatableAbilities.Items)
	{
		TSubclassOf<UGameplayAbility> SpecAbilityClass = Spec.Ability->GetClass();
		if (SpecAbilityClass == AbilityClass)
		{
			if (!OptionalSourceObject || (OptionalSourceObject && Spec.SourceObject == OptionalSourceObject))
			{
				return Spec.Handle;
			}
		}
	}
	return FGameplayAbilitySpecHandle();
}
