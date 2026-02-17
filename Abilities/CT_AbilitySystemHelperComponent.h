// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "Components/ActorComponent.h"
#include "CT_AbilitySystemHelperComponent.generated.h"

class UCT_AbilitySystemComponent;

DECLARE_LOG_CATEGORY_EXTERN(LogACT_AbilitySystemHelperComponent, Error, All);

USTRUCT(BlueprintType)
struct FCTDefaultAbilityInfo
{
	GENERATED_BODY()

	// Type of ability to grant
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TSubclassOf<class UGameplayAbility> AbilityType;

	// Tag used to process input for the ability
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	FGameplayTag InputTag;
};

USTRUCT(BlueprintType)
struct FCTDefaultAttributeInfo
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	TSubclassOf<class UCT_AttributeSet> AttributeSetType;

	// Gameplay Effect for the default values of the attribute specified
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	TSubclassOf<class UGameplayEffect> EffectsToSetDefaultAttributeValues;

};

// This class is meant to create a consistent location for editing the starting abilities, effects, and attributes of a character regardless of its a Player or NPC
UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class CAPTAINTOAD_API UCT_AbilitySystemHelperComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	// Functions -----------------------------------------------------------------------------------------------///

	void AddDefaultAbilityElements();
	bool SetASCandReplication();

	UFUNCTION(BlueprintCallable)
	UCT_AbilitySystemComponent* GetCTAbilitySystemComponent();

	// Properties ----------------------------------------------------------------------------------------------///
	TObjectPtr<UCT_AbilitySystemComponent> AbilitySystemComponent;

	UPROPERTY(EditAnywhere, Category="Abilities")
	TArray<FCTDefaultAbilityInfo> DefaultAbilityInfo;

	UPROPERTY(EditAnywhere, Category="Abilities")
	TArray<FCTDefaultAttributeInfo> DefaultAttributeInfo;
	
	UPROPERTY(EditAnywhere, Category="Abilities")
	TArray<TSubclassOf<class UGameplayEffect>> DefaultEffects;
	
		
protected:
	// Functions -----------------------------------------------------------------------------------------------///
	virtual void BeginPlay() override;
	
	// Properties ----------------------------------------------------------------------------------------------///
		
};
