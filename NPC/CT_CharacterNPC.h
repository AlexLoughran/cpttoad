// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CaptainToad/Abilities/CT_AbilitySystemInterface.h"
#include "CaptainToad/Character/CT_Character.h"
#include "CT_CharacterNPC.generated.h"

class UCT_NPCPerceptionComponent;
class UCT_AbilitySystemHelperComponent;
class UCT_NPCStateTreeComponent;
class UCT_SpawningDataAsset;

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnNPCSetupComplete);

UCLASS()
class CAPTAINTOAD_API ACT_CharacterNPC : public ACT_Character, public ICT_AbilitySystemInterface
{
	GENERATED_BODY()

public:
	// Functions -------------------------------------------------------------------------------------------///
	ACT_CharacterNPC(const class FObjectInitializer& ObjectInitializer);
	void PossessedBy(AController* NewController);

	UFUNCTION(BlueprintCallable, Category = "NPC")
	ACT_NPCController* GetNPCController();

	UFUNCTION(BlueprintCallable, Category = "NPC")
	UCT_NPCStateTreeComponent* GetNPCStateTreeComponent();

	UFUNCTION(BlueprintCallable, Category = "NPC")
	UCT_NPCPerceptionComponent* GetNPCPerceptionComponent();

	//// Implement the AbilitySystemInterface
	UFUNCTION(BlueprintCallable, Category = "NPC")
	virtual class UCT_AbilitySystemComponent* GetCTAbilitySystemComponent() const override;
	virtual bool InitiateAbilitySystemComponent() override;
	//// Implement the AbilitySystemInterface

	// Properties -------------------------------------------------------------------------------------------///
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "AbilitySystem")
	TObjectPtr<UCT_AbilitySystemHelperComponent> AbilitySystemHelper;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "StateTree")
	TObjectPtr<UCT_NPCStateTreeComponent> StateTreeComponent;

	UPROPERTY(BlueprintAssignable)
	FOnNPCSetupComplete OnNPCSetupComplete;
	
	UPROPERTY()
	TObjectPtr<UCT_SpawningDataAsset> SpawningDataAsset;
protected:
	// Functions -------------------------------------------------------------------------------------------///
	
	// Properties -------------------------------------------------------------------------------------------///
	
	
};
