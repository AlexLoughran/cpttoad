// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CaptainToad/NPC/StateTree/CT_StateTreeTaskBlueprintBase.h"
#include "CT_STT_SearchForPatrolRoute.generated.h"

class UCT_PatrolComponent;

DECLARE_LOG_CATEGORY_EXTERN(LogSTTSearchForPatrolRoute, Log, All);

UCLASS()
class CAPTAINTOAD_API UCT_STT_SearchForPatrolRoute : public UCT_StateTreeTaskBlueprintBase
{
	GENERATED_BODY()

public:
	// Functions: --------------------------------------------------------------------------------------------------///

	virtual EStateTreeRunStatus EnterState(FStateTreeExecutionContext& Context, const FStateTreeTransitionResult& Transition) override;

	virtual EStateTreeRunStatus Tick(FStateTreeExecutionContext& Context, const float DeltaTime) override;

	// Properties: -------------------------------------------------------------------------------------------------///
	UPROPERTY(EditAnywhere, Category = Context)
	TObjectPtr<UCT_PatrolComponent> PatrolComponent;

	UPROPERTY(EditAnywhere, Category = Output)
	bool bPatrolSearchSucceeded;

protected:

	// Functions: --------------------------------------------------------------------------------------------------///

	

	// Properties: -------------------------------------------------------------------------------------------------///
	bool bSearchIsComplete = false;
};
