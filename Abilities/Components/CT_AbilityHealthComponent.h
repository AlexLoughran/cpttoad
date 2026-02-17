// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"

#include "CT_AbilityHealthComponent.generated.h"

class UAbilitySystemComponent;
class UGameplayEffectTypes;
struct FOnAttributeChangeData;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnHealthChangeSignature, float, NewValue, float, OldValue);

// AC that holds the delegates for when Human Health Attributes change
UCLASS(Blueprintable)
class CAPTAINTOAD_API UCT_AbilityHealthComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	UPROPERTY(BlueprintAssignable, Category = Attribute)
	FOnHealthChangeSignature OnHealthChange;

protected:
	virtual void BeginPlay() override;
	void HealthDelegate(const FOnAttributeChangeData& Data);

	bool bBoundDelegate = false;
	
};
