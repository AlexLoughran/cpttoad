// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"

#include "CT_AbilityGhostComponent.generated.h"

class UAbilitySystemComponent;
class UGameplayEffectTypes;
struct FOnAttributeChangeData;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnGhostManaChangeSignature, float, NewValue, float, OldValue);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnGhostHealthChangeSignature, float, NewValue, float, OldValue);

// AC that holds the delegates for when Ghost Attributes change
UCLASS(Blueprintable)
class CAPTAINTOAD_API UCT_AbilityGhostComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	UPROPERTY(BlueprintAssignable, Category = Attribute)
	FOnGhostManaChangeSignature OnGhostManaChange;
	
	UPROPERTY(BlueprintAssignable, Category = Attribute)
	FOnGhostHealthChangeSignature OnGhostHealthChange;
	
protected:
	virtual void BeginPlay() override;
	void GhostManaDelegate(const FOnAttributeChangeData& Data);
	void GhostHealthDelegate(const FOnAttributeChangeData& Data);

	bool bBoundDelegate = false;
	
};
