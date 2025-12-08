// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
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

	
};
