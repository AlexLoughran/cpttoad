// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"

#include "CT_NPCPerceptionBalancing.generated.h"

USTRUCT(BlueprintType)
struct FCTPerceptionClassResponse
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly)
	TSubclassOf<UAISense> SenseClass;
	
	UPROPERTY(BlueprintReadOnly)
	TObjectPtr<AActor> Source = nullptr;

	UPROPERTY(BlueprintReadOnly)
	bool bNewStimulus = true;

	UPROPERTY(BlueprintReadOnly)
	int SuspicionPriority = 0;

	UPROPERTY(BlueprintReadOnly)
	int FearPriority = 0;
};

UCLASS()
class CAPTAINTOAD_API UCT_NPCPerceptionBalancing : public UPrimaryDataAsset
{
	GENERATED_BODY()

public:

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<FCTPerceptionClassResponse> PerceptionClassResponse;
	
};
