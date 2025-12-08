// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/StateTreeComponentSchema.h"
#include "CT_NPCStateTreeComponentSchema.generated.h"

class AAIController;

UCLASS()
class CAPTAINTOAD_API UCT_NPCStateTreeComponentSchema : public UStateTreeComponentSchema
{
	GENERATED_BODY()
public:
	UCT_NPCStateTreeComponentSchema(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());
	virtual void PostLoad() override;
	virtual bool IsStructAllowed(const UScriptStruct* InScriptStruct) const override;
	virtual bool SetContextRequirements(UBrainComponent& BrainComponent, FStateTreeExecutionContext& Context, bool bLogErrors = false) const;

#if WITH_EDITOR
	virtual void PostEditChangeChainProperty(FPropertyChangedChainEvent& PropertyChangedEvent) override;
#endif 

protected:
	UPROPERTY(EditAnywhere, Category = "Defaults", NoClear)
	TSubclassOf<AAIController> AIControllerClass = nullptr;
};
