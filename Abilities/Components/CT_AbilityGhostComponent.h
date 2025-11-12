// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"

#include "CT_AbilityGhostComponent.generated.h"

class UAbilitySystemComponent;
class UGameplayEffectTypes;
struct FOnAttributeChangeData;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnManaChangeSignature, float, NewValue, float, OldValue);

UCLASS(Blueprintable)
class CAPTAINTOAD_API UCT_AbilityGhostComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	UPROPERTY(BlueprintAssignable, Category = Attribute)
	FOnManaChangeSignature OnManaChange;
	
protected:
	virtual void BeginPlay() override;
	void GhostManaDelegate(const FOnAttributeChangeData& Data);

	bool bBoundDelegate = false;
	
};
