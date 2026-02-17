// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "CaptainToad/Data/CT_DataTypes.h"

#include "CT_NPCController.generated.h"

UCLASS()
class CAPTAINTOAD_API ACT_NPCController : public AAIController
{
	GENERATED_BODY()

public:
	// Functions -------------------------------------------------------------------------------------------///
	ACT_NPCController(const FObjectInitializer& ObjectInitializer);
	virtual void OnPossess(APawn* InPawn) override;
	virtual void UpdateControlRotation(float DeltaTime, bool bUpdatePawn) override;
	
	/** IGenericTeamAgentInterface overrides */
	virtual void SetGenericTeamId(const FGenericTeamId& InTeamID) override;
	virtual FGenericTeamId GetGenericTeamId() const override;
	virtual ETeamAttitude::Type GetTeamAttitudeTowards(const AActor& Other) const override; // The main function

	UFUNCTION(BlueprintCallable)
	void SetNPCBehaviorState(ECT_NPCBehaviorState NewBehaviorState);

	UFUNCTION(BlueprintCallable)
	ECT_NPCBehaviorState GetNPCBehaviorState();

	UFUNCTION(BlueprintCallable)
	void SetTargetPerceptionStimulus(FCTPerceptionStimulus& NewPerceptionStimulus);

	UFUNCTION(BlueprintCallable)
	FCTPerceptionStimulus GetTargetPerceptionStimulus();

protected:
	// Properties: -----------------------------------------------------------------------------------------///
	FGenericTeamId TeamId;
	FCTPerceptionStimulus TargetPerceptionStimulus;
	ECT_NPCBehaviorState BehaviorState;
};

