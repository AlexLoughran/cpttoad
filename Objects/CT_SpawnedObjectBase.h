// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "CT_SpawnedObjectBase.generated.h"

class UCT_SpawnedObjectAnchorComponent;

UCLASS()
class CAPTAINTOAD_API ACT_SpawnedObjectBase : public AActor
{
	GENERATED_BODY()
	
public:	
	ACT_SpawnedObjectBase();


	UPROPERTY(BlueprintReadOnly, EditDefaultsOnly)
	FVector AnchorComponentRelativeLocation;

	UPROPERTY(BlueprintReadWrite, EditDefaultsOnly)
	UCT_SpawnedObjectAnchorComponent* AnchorComponent;


};
