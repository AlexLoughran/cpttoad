// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemComponent.h"
#include "AttributeSet.h"
#include "CT_AttributeSet.h"

#include "CT_Perception_AttributeSet.generated.h"

UCLASS()
class CAPTAINTOAD_API UCT_Perception_AttributeSet : public UCT_AttributeSet
{
	GENERATED_BODY()
	
public:

	UPROPERTY(BlueprintReadOnly, Category = "Perception", ReplicatedUsing = OnRep_Damage_Enabled)
	FGameplayAttributeData Damage_Enabled;
	ATTRIBUTE_ACCESSORS(UCT_Perception_AttributeSet, Damage_Enabled)
	
	UPROPERTY(BlueprintReadOnly, Category = "Perception", ReplicatedUsing = OnRep_Damage_MaxAge)
	FGameplayAttributeData Damage_MaxAge;
	ATTRIBUTE_ACCESSORS(UCT_Perception_AttributeSet, Damage_MaxAge)

	UPROPERTY(BlueprintReadOnly, Category = "Perception", ReplicatedUsing = OnRep_Touch_Enabled)
	FGameplayAttributeData Touch_Enabled;
	ATTRIBUTE_ACCESSORS(UCT_Perception_AttributeSet, Touch_Enabled)
	
	UPROPERTY(BlueprintReadOnly, Category = "Perception", ReplicatedUsing = OnRep_Touch_MaxAge)
	FGameplayAttributeData Touch_MaxAge;
	ATTRIBUTE_ACCESSORS(UCT_Perception_AttributeSet, Touch_MaxAge)

	UPROPERTY(BlueprintReadOnly, Category = "Perception", ReplicatedUsing = OnRep_Sight_Enabled)
	FGameplayAttributeData Sight_Enabled;
	ATTRIBUTE_ACCESSORS(UCT_Perception_AttributeSet, Sight_Enabled)

	UPROPERTY(BlueprintReadOnly, Category = "Perception", ReplicatedUsing = OnRep_Sight_MaxAge)
	FGameplayAttributeData Sight_MaxAge;
	ATTRIBUTE_ACCESSORS(UCT_Perception_AttributeSet, Sight_MaxAge)
	
	UPROPERTY(BlueprintReadOnly, Category = "Perception", ReplicatedUsing = OnRep_Sight_SightRadius)
	FGameplayAttributeData Sight_SightRadius;
	ATTRIBUTE_ACCESSORS(UCT_Perception_AttributeSet, Sight_SightRadius)

	UPROPERTY(BlueprintReadOnly, Category = "Perception", ReplicatedUsing = OnRep_Sight_LoseSightRadius)
	FGameplayAttributeData Sight_LoseSightRadius;
	ATTRIBUTE_ACCESSORS(UCT_Perception_AttributeSet, Sight_LoseSightRadius)

	UPROPERTY(BlueprintReadOnly, Category = "Perception", ReplicatedUsing = OnRep_Sight_VisionAngleDegrees)
	FGameplayAttributeData Sight_VisionAngleDegrees;
	ATTRIBUTE_ACCESSORS(UCT_Perception_AttributeSet, Sight_VisionAngleDegrees)

	UPROPERTY(BlueprintReadOnly, Category = "Perception", ReplicatedUsing = OnRep_Sight_AutoSuccessRange)
	FGameplayAttributeData Sight_AutoSuccessRange;
	ATTRIBUTE_ACCESSORS(UCT_Perception_AttributeSet, Sight_AutoSuccessRange)

	UPROPERTY(BlueprintReadOnly, Category = "Perception", ReplicatedUsing = OnRep_Sight_POVBackwardOffset)
	FGameplayAttributeData Sight_POVBackwardOffset;
	ATTRIBUTE_ACCESSORS(UCT_Perception_AttributeSet, Sight_POVBackwardOffset)

	UPROPERTY(BlueprintReadOnly, Category = "Perception", ReplicatedUsing = OnRep_Sight_NearClippingRadius)
	FGameplayAttributeData Sight_NearClippingRadius;
	ATTRIBUTE_ACCESSORS(UCT_Perception_AttributeSet, Sight_NearClippingRadius)

	UPROPERTY(BlueprintReadOnly, Category = "Perception", ReplicatedUsing = OnRep_Hearing_Enabled)
	FGameplayAttributeData Hearing_Enabled;
	ATTRIBUTE_ACCESSORS(UCT_Perception_AttributeSet, Hearing_Enabled)

	UPROPERTY(BlueprintReadOnly, Category = "Perception", ReplicatedUsing = OnRep_Hearing_MaxAge)
	FGameplayAttributeData Hearing_MaxAge;
	ATTRIBUTE_ACCESSORS(UCT_Perception_AttributeSet, Hearing_MaxAge)

	UPROPERTY(BlueprintReadOnly, Category = "Perception", ReplicatedUsing = OnRep_Hearing_HearingRange)
	FGameplayAttributeData Hearing_HearingRange;
	ATTRIBUTE_ACCESSORS(UCT_Perception_AttributeSet, Hearing_HearingRange)
	

	// AttributeSet Overrides
	virtual void PreAttributeChange(const FGameplayAttribute& Attribute, float& NewValue) override;
	virtual void PostGameplayEffectExecute(const FGameplayEffectModCallbackData& Data) override;
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;


protected:
	UFUNCTION()
	void OnRep_Damage_Enabled(const FGameplayAttributeData& OldValue);
	
	UFUNCTION()
	void OnRep_Damage_MaxAge(const FGameplayAttributeData& OldValue);

	UFUNCTION()
	void OnRep_Touch_Enabled(const FGameplayAttributeData& OldValue);

	UFUNCTION()
	void OnRep_Touch_MaxAge(const FGameplayAttributeData& OldValue);

	UFUNCTION()
	void OnRep_Sight_Enabled(const FGameplayAttributeData& OldValue);

	UFUNCTION()
	void OnRep_Sight_MaxAge(const FGameplayAttributeData& OldValue);

	UFUNCTION()
	void OnRep_Sight_SightRadius(const FGameplayAttributeData& OldValue);

	UFUNCTION()
	void OnRep_Sight_LoseSightRadius(const FGameplayAttributeData& OldValue);

	UFUNCTION()
	void OnRep_Sight_VisionAngleDegrees(const FGameplayAttributeData& OldValue);

	UFUNCTION()
	void OnRep_Sight_AutoSuccessRange(const FGameplayAttributeData& OldValue);

	UFUNCTION()
	void OnRep_Sight_POVBackwardOffset(const FGameplayAttributeData& OldValue);

	UFUNCTION()
	void OnRep_Sight_NearClippingRadius(const FGameplayAttributeData& OldValue);

	UFUNCTION()
	void OnRep_Hearing_Enabled(const FGameplayAttributeData& OldValue);

	UFUNCTION()
	void OnRep_Hearing_MaxAge(const FGameplayAttributeData& OldValue);

	UFUNCTION()
	void OnRep_Hearing_HearingRange(const FGameplayAttributeData& OldValue);
	
};
