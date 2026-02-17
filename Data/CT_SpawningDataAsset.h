// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "CT_DataTypes.h"

#include "CT_SpawningDataAsset.generated.h"

class ACT_CharacterNPC;
class ACT_NPCController;
class ACT_SpawnedObjectBase;
class UStateTree;

UCLASS()
class CAPTAINTOAD_API UCT_SpawningDataAsset : public UPrimaryDataAsset
{
	GENERATED_BODY()
	
public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Spawn Data")
	FString SpawningDataName;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Spawn Data")
	ECT_TypeToSpawn TypeToSpawn;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Spawn Data", meta = (EditCondition = "TypeToSpawn == ECT_TypeToSpawn::Object", EditConditionHides))
	TSubclassOf<AActor> ObjectClass;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Spawn Data", meta = (EditCondition = "TypeToSpawn == ECT_TypeToSpawn::NPC", EditConditionHides))
	TSubclassOf<ACT_CharacterNPC> NPCClass;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Spawn Data", meta = (EditCondition = "TypeToSpawn == ECT_TypeToSpawn::NPC", EditConditionHides))
	TSubclassOf<ACT_NPCController> ControllerClass;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Spawn Data", meta = (EditCondition = "TypeToSpawn == ECT_TypeToSpawn::NPC", EditConditionHides))
	TObjectPtr<UStateTree> StateTree;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Spawn Data", meta = (EditCondition = "TypeToSpawn == ECT_TypeToSpawn::NPC", EditConditionHides))
	bool bNPCShouldPatrol;
	
	
};
