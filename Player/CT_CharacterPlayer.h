// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CT_PlayerState.h"
#include "CaptainToad/Abilities/CT_AbilitySystemInterface.h"
#include "CaptainToad/Character/CT_Character.h"

#include "CT_CharacterPlayer.generated.h"

class ACT_InteractableBase;
class ACT_PlayerCamera;
class ACT_PlayerController;
class UAIPerceptionStimuliSourceComponent;
class UCameraComponent;
class UCT_AbilitySystemComponent;
class UCT_AbilitySystemHelperComponent;
class UInputAction;
class UInputMappingContext;
class USpringArmComponent;
struct FInputActionValue;

UCLASS()
class CAPTAINTOAD_API ACT_CharacterPlayer : public ACT_Character, public ICT_AbilitySystemInterface
{
	GENERATED_BODY()

public:
	// Functions ------------------------------------------------------------------------------------------------------------------

	ACT_CharacterPlayer(const class FObjectInitializer& ObjectInitializer);
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
	virtual void PossessedBy(AController* NewController) override;
	virtual bool InitiateAbilitySystemComponent() override;
	virtual void BeginPlay() override;
	
	void Rotate(const FInputActionValue& InputActionValue);
	void Move(const FInputActionValue& InputActionValue);
	void Interact(const FInputActionValue& InputActionValue);
	void GhostSpellBegin(const FInputActionValue& InputActionValue);
	void GhostSpellEnd(const FInputActionValue& InputActionValue);
	void OpenDoor(const FInputActionValue& InputActionValue);

	UFUNCTION(BlueprintCallable, Category = "CharacterPlayer")
	ACT_PlayerController* GetCTPlayerController() const;

	UFUNCTION(BlueprintCallable, Category = "CharacterPlayer")
	ACT_PlayerState* GetCTPlayerState() const;

	UFUNCTION(BlueprintCallable, Category = "CharacterPlayer")
	virtual UCT_AbilitySystemComponent* GetCTAbilitySystemComponent() const override;


	// Properties ------------------------------------------------------------------------------------------------------------------
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	TObjectPtr<USkeletalMeshComponent> PawnMesh;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "AbilitySystem")
	TObjectPtr<UCT_AbilitySystemHelperComponent> AbilitySystemHelper;

	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	TObjectPtr<UAIPerceptionStimuliSourceComponent> StimuliSource;
	
	UPROPERTY(BlueprintReadWrite, EditDefaultsOnly)
	TObjectPtr<UInputMappingContext> IMC_Player;

	UPROPERTY(BlueprintReadWrite, EditDefaultsOnly)
	TObjectPtr<UInputAction> MoveAction;

	UPROPERTY(BlueprintReadWrite, EditDefaultsOnly)
	TObjectPtr<UInputAction> RotateAction;

	UPROPERTY(BlueprintReadWrite, EditDefaultsOnly)
	TObjectPtr<UInputAction> InteractAction;

	UPROPERTY(BlueprintReadWrite, EditDefaultsOnly)
	TObjectPtr<UInputAction> TriggerCloseInteractablesAction;
	
	UPROPERTY(BlueprintReadWrite, EditDefaultsOnly)
	TObjectPtr<UInputAction> GhostAction;

	UPROPERTY(BlueprintReadOnly)
	ACT_PlayerCamera* PlayerCameraActor;

	UPROPERTY(BlueprintReadOnly)
	FGameplayTag InteractAbilityTag;

	UPROPERTY(BlueprintReadOnly)
	FGameplayTag GhostSpellAbilityTag;
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	FGameplayTag TriggerCloseInteractablesAbilityTag;

	UPROPERTY(BlueprintReadOnly)
	TArray<ACT_InteractableBase*> Interactables;
protected:

	// Functions ------------------------------------------------------------------------------------------------------------------
	virtual void OnRep_PlayerState() override;
	
};


