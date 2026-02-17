// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CT_AttributeSet.h"
#include "AbilitySystemComponent.h"

#include "CT_Ghost_AttributeSet.generated.h"

UCLASS()
class CAPTAINTOAD_API UCT_Ghost_AttributeSet : public UCT_AttributeSet
{
	GENERATED_BODY()

public:
	UCT_Ghost_AttributeSet();

	UPROPERTY(BlueprintReadOnly, Category = "Ghost", ReplicatedUsing = OnRep_GhostMana)
	FGameplayAttributeData GhostMana;
	ATTRIBUTE_ACCESSORS(UCT_Ghost_AttributeSet, GhostMana)

	UPROPERTY(BlueprintReadOnly, Category = "Ghost", ReplicatedUsing = OnRep_GhostManaMax)
	FGameplayAttributeData GhostManaMax;
	ATTRIBUTE_ACCESSORS(UCT_Ghost_AttributeSet, GhostManaMax)

	UPROPERTY(BlueprintReadOnly, Category = "Ghost", ReplicatedUsing = OnRep_GhostHealth)
	FGameplayAttributeData GhostHealth;
	ATTRIBUTE_ACCESSORS(UCT_Ghost_AttributeSet, GhostHealth)

	UPROPERTY(BlueprintReadOnly, Category = "Ghost", ReplicatedUsing = OnRep_GhostHealthMax)
	FGameplayAttributeData GhostHealthMax;
	ATTRIBUTE_ACCESSORS(UCT_Ghost_AttributeSet, GhostHealthMax)



public:
	// AttributeSet Overrides
	virtual void PreAttributeChange(const FGameplayAttribute& Attribute, float& NewValue) override;
	//virtual void PostAttributeChange(const FGameplayAttribute& Attribute, float OldValue, float NewValue) override;
	//virtual bool PreGameplayEffectExecute(struct FGameplayEffectModCallbackData& Data) override;
	virtual void PostGameplayEffectExecute(const FGameplayEffectModCallbackData& Data) override;

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

protected:
	UFUNCTION()
	void OnRep_GhostMana(const FGameplayAttributeData& OldValue);

	UFUNCTION()
	void OnRep_GhostManaMax(const FGameplayAttributeData& OldValue);

	UFUNCTION()
	void OnRep_GhostHealth(const FGameplayAttributeData& OldValue);

	UFUNCTION()
	void OnRep_GhostHealthMax(const FGameplayAttributeData& OldValue);
};
