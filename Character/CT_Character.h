// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "AbilitySystemComponent.h"

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "GameplayTagAssetInterface.h"


#include "CT_Character.generated.h"

class UCT_AbilitySystemComponent;

UCLASS()
class CAPTAINTOAD_API ACT_Character : public ACharacter, public IGameplayTagAssetInterface
{
	GENERATED_BODY()

public:
	// Functions: ---------------------------------------------------------------------------------------------///
	

	// Implement Gameplay Tags Interface
	void GetOwnedGameplayTags(FGameplayTagContainer& TagContainer) const;
	bool HasMatchingGameplayTag(FGameplayTag TagToCheck) const;
	bool HasAllMatchingGameplayTags(const FGameplayTagContainer& TagsToCheck) const;
	bool HasAnyMatchingGameplayTags(const FGameplayTagContainer& TagsToCheck) const;

	// Properties: ---------------------------------------------------------------------------------------------///
	UPROPERTY()
	UCT_AbilitySystemComponent* AbilitySystemComponent;

protected:
	// Functions: ---------------------------------------------------------------------------------------------///


};
