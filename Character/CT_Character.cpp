// Fill out your copyright notice in the Description page of Project Settings.


#include "CT_Character.h"

#include "CaptainToad/Abilities/CT_AbilitySystemComponent.h"


void ACT_Character::GetOwnedGameplayTags(FGameplayTagContainer& TagContainer) const
{
	if (AbilitySystemComponent)
	{
		AbilitySystemComponent->GetOwnedGameplayTags(TagContainer);
	}
}

bool ACT_Character::HasMatchingGameplayTag(FGameplayTag TagToCheck) const
{
	if (AbilitySystemComponent)
	{
		return AbilitySystemComponent->HasMatchingGameplayTag(TagToCheck);
	}
	return false;
}

bool ACT_Character::HasAllMatchingGameplayTags(const FGameplayTagContainer& TagsToCheck) const
{
	if (AbilitySystemComponent)
	{
		return AbilitySystemComponent->HasAllMatchingGameplayTags(TagsToCheck);
	}
	return false;
}

bool ACT_Character::HasAnyMatchingGameplayTags(const FGameplayTagContainer& TagsToCheck) const
{
	if (AbilitySystemComponent)
	{
		return AbilitySystemComponent->HasAnyMatchingGameplayTags(TagsToCheck);
	}
	return false;
}

