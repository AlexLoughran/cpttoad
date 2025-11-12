// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "CT_CharacterMovementComponent.generated.h"

class UCT_AbilitySystemComponent;
class UCT_Move_AttributeSet;

UCLASS()
class CAPTAINTOAD_API UCT_CharacterMovementComponent : public UCharacterMovementComponent
{
	GENERATED_BODY()
public:

	// Functions ----------------------------------------------------------------------------------------------///

	virtual void BeginPlay() override;
	virtual float GetMaxSpeed() const override;
	virtual float GetGravityZ() const override;

	void InitializeMovementValuesFromAttributeSet(UCT_AbilitySystemComponent* ASC);

protected:
	UPROPERTY()
	const UCT_Move_AttributeSet* MoveAttributeSet;
};
