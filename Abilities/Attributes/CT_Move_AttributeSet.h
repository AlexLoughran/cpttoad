// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CT_AttributeSet.h"
#include "AbilitySystemComponent.h"

#include "CT_Move_AttributeSet.generated.h"

UCLASS()
class CAPTAINTOAD_API UCT_Move_AttributeSet : public UCT_AttributeSet
{
	GENERATED_BODY()

public:
	
	UCT_Move_AttributeSet();
	
	UPROPERTY(BlueprintReadOnly, Category = "Movement", ReplicatedUsing = OnRep_GravityModifier)
	FGameplayAttributeData GravityModifier;
	ATTRIBUTE_ACCESSORS(UCT_Move_AttributeSet, GravityModifier)
	
	UPROPERTY(BlueprintReadOnly, Category = "Movement", ReplicatedUsing = OnRep_MoveSpeedMax)
	FGameplayAttributeData MoveSpeedMax;
	ATTRIBUTE_ACCESSORS(UCT_Move_AttributeSet, MoveSpeedMax)

	UPROPERTY(BlueprintReadOnly, Category = "Movement", ReplicatedUsing = OnRep_MoveSpeedModifier)
	FGameplayAttributeData MoveSpeedModifier;
	ATTRIBUTE_ACCESSORS(UCT_Move_AttributeSet, MoveSpeedModifier)

	// AttributeSet Overrides
	virtual void PreAttributeChange(const FGameplayAttribute& Attribute, float& NewValue) override;
	//virtual void PostAttributeChange(const FGameplayAttribute& Attribute, float OldValue, float NewValue) override;
	//virtual bool PreGameplayEffectExecute(struct FGameplayEffectModCallbackData& Data) override;
	virtual void PostGameplayEffectExecute(const FGameplayEffectModCallbackData& Data) override;

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

protected:
	UFUNCTION()
	void OnRep_GravityModifier(const FGameplayAttributeData& OldGravityModifier);

	UFUNCTION()
	void OnRep_MoveSpeedMax(const FGameplayAttributeData& OldMoveSpeedMax);

	UFUNCTION()
	void OnRep_MoveSpeedModifier(const FGameplayAttributeData& OldMoveSpeedModifier);
};
