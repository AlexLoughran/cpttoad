// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "AbilitySystemComponent.h"
#include "CoreMinimal.h"

#include "CT_AbilitySystemComponent.generated.h"


UCLASS(meta=(BlueprintSpawnableComponent))
class CAPTAINTOAD_API UCT_AbilitySystemComponent : public UAbilitySystemComponent
{
	GENERATED_BODY()

public:	

	// Functions ----------------------------------------------------------------------------------------///
	
	UCT_AbilitySystemComponent();

	UFUNCTION(BlueprintPure, Category = "Abilities")
	FGameplayAbilitySpecHandle FindAbilitySpecHandleForClass(TSubclassOf<UGameplayAbility> AbilityClass, UObject* OptionalSourceObject=nullptr);
	
	
	// Properties ---------------------------------------------------------------------------------------///

	
	
protected:
	// Functions ----------------------------------------------------------------------------------------///
	
};
