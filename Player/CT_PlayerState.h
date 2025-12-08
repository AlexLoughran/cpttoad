// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CaptainToad/Abilities/CT_AbilitySystemInterface.h"
#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "GameFramework/PlayerState.h"

#include "CT_PlayerState.generated.h"

class UCT_AbilitySystemComponent;

UCLASS()
class CAPTAINTOAD_API ACT_PlayerState : public APlayerState, public ICT_AbilitySystemInterface
{
	GENERATED_BODY()
public:
	// Functions: ------------------------------------------------------------------------------------------///

	ACT_PlayerState();

	/// Implement Functions from ICT_AbilitySystemInterface
	UFUNCTION(BlueprintCallable, Category = "Player State")
	virtual class UCT_AbilitySystemComponent* GetCTAbilitySystemComponent() const override;
	virtual bool InitiateAbilitySystemComponent() override;
	
	// Properties: ------------------------------------------------------------------------------------------///
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	UCT_AbilitySystemComponent* AbilitySystemComponent;

	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	FGameplayTag PlayerTag = FGameplayTag::RequestGameplayTag("Player.Type.Ghost");
};
