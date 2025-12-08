// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/StateTreeComponent.h"

#include "CT_NPCStateTreeComponent.generated.h"


UCLASS(BlueprintType, meta = (BlueprintSpawnableComponent))
class CAPTAINTOAD_API UCT_NPCStateTreeComponent : public UStateTreeComponent
{
	GENERATED_BODY()

public:
	virtual void BeginPlay() override;
	virtual void ValidateStateTreeReference() override {};
	
	UFUNCTION(BlueprintCallable, Category = "Extended State Tree")
	void SetStateTreeWithRestart(UStateTree* InStateTree);

	UFUNCTION(BlueprintCallable, Category = "Extended State Tree")
	const UStateTree* GetStateTree() const { return StateTreeRef.GetStateTree(); }
	
	//~ BEGIN IStateTreeSchemaProvider
	virtual TSubclassOf<UStateTreeSchema> GetSchema() const override;
	//~ END

	virtual bool SetContextRequirements(FStateTreeExecutionContext& Context, bool bLogErrors = false) override;
};
