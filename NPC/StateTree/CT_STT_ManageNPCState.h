// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CT_StateTreeTaskBlueprintBase.h"
#include "CaptainToad/Data/CT_DataTypes.h"
#include "CT_STT_ManageNPCState.generated.h"

class ACT_CharacterNPC;
class ACT_NPCController;

DECLARE_LOG_CATEGORY_EXTERN(LogACT_STTaskManageNPCState, Error, All);

UCLASS()
class CAPTAINTOAD_API UCT_STT_ManageNPCState : public UCT_StateTreeTaskBlueprintBase
{
	GENERATED_BODY()

public:

	// Functions: --------------------------------------------------------------------------------------------------///

	virtual EStateTreeRunStatus EnterState(FStateTreeExecutionContext& Context, const FStateTreeTransitionResult& Transition) override;

	UFUNCTION()
	void UpdateBehaviorState(FCTStimulusUpdateResult StimulusUpdateResult);

	// Properties: -------------------------------------------------------------------------------------------------///
	
	UPROPERTY(EditAnywhere, Category = Context)
	TObjectPtr<ACT_CharacterNPC> NPCCharacter;

	UPROPERTY(EditAnywhere, Category = Context)
	TObjectPtr<ACT_NPCController> NPCController;

	UPROPERTY(EditAnywhere, Category = Input)
	FGameplayTag BehaviorStateIsNewTag;

	UPROPERTY(EditAnywhere, Category = Input)
	FGameplayTag TargetStimulusIsNewTag;

	UPROPERTY(EditAnywhere, Category = Output)
	FCTPerceptionStimulus TargetStimulus;

	UPROPERTY(EditAnywhere, Category = Output)
	FVector TargetStimulusLocation = FVector::ZeroVector;

	/*
	UPROPERTY(EditAnywhere, Category = Output)
	FCTPerceptionStimulus CurrentPriorityStimulus;
	
	UPROPERTY(EditAnywhere)
	ECT_NPCBehaviorState BehaviorState = ECT_NPCBehaviorState::ECT_Max;
	*/
};
