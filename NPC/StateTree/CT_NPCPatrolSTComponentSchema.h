// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CT_NPCStateTreeComponentSchema.h"
#include "CT_NPCPatrolSTComponentSchema.generated.h"

class UCT_PatrolComponent;

UCLASS()
class CAPTAINTOAD_API UCT_NPCPatrolSTComponentSchema : public UCT_NPCStateTreeComponentSchema
{
	GENERATED_BODY()

public:
	UCT_NPCPatrolSTComponentSchema(const FObjectInitializer& ObjectInitializer);
	
	virtual void PostLoad() override;
	
	virtual bool SetContextRequirements(UBrainComponent& BrainComponent, FStateTreeExecutionContext& Context, bool bLogErrors = false) const override;

#if WITH_EDITOR
	virtual void PostEditChangeChainProperty(FPropertyChangedChainEvent& PropertyChangedEvent) override;
#endif // WITH_EDITOR
	
protected:
	UPROPERTY(EditAnywhere, Category = "Defaults", NoClear)
	TSubclassOf<UCT_PatrolComponent> PatrolComponentClass;

private:
	inline static const FName PatrolComponentContextName = FName(TEXT("PatrolComponent"));
};
