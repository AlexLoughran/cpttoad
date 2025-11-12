// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "CT_AbilitySystemInterface.generated.h"

class UCT_AbilitySystemComponent;

UINTERFACE(MinimalAPI)
class UCT_AbilitySystemInterface : public UInterface
{
	GENERATED_BODY()
};

class CAPTAINTOAD_API ICT_AbilitySystemInterface
{
	GENERATED_BODY()
public:
	virtual UCT_AbilitySystemComponent* GetCTAbilitySystemComponent() const = 0;
	virtual bool InitiateAbilitySystemComponent() = 0;
 	
};