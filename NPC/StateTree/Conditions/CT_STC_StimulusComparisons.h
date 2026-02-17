// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "AITypes.h"
#include "StateTreeConditionBase.h"
#include "StateTreeAnyEnum.h"
#include "CoreMinimal.h"
#include "Blueprint/StateTreeConditionBlueprintBase.h"
#include "CaptainToad/Data/CT_DataTypes.h"
#include "CT_STC_StimulusComparisons.generated.h"

#define UE_API CAPTAINTOAD_API
//CAPTAINTOAD_API

DECLARE_LOG_CATEGORY_EXTERN(LogSTCStimulusComparisons, Log, All);

class ACT_NPCController;

struct FStateTreeDataView;

USTRUCT()
struct FStimulusCompareNPCStateConditionInstanceData
{
	GENERATED_BODY()
	
	UPROPERTY(EditAnywhere, Category = "Context")
	ACT_NPCController* NPCController;

	UPROPERTY(EditAnywhere, Category = "Parameter")
	ECT_NPCBehaviorState TargetBehaviorState;
	
	//UPROPERTY(EditAnywhere, Category = "Input")
	//UPROPERTY(EditAnywhere, Category = "Output")
	//UPROPERTY(EditAnywhere, Category = "Parameter")
};
STATETREE_POD_INSTANCEDATA(FStimulusCompareNPCStateConditionInstanceData);

/**
 * Condition comparing NPCBehaviorState in Controller against selected value.
 */
USTRUCT(DisplayName = "NPCBehaviorState Compare")
struct FStimulusCompareNPCStateCondition : public FStateTreeConditionCommonBase
{
	GENERATED_BODY()

	using FInstanceDataType = FStimulusCompareNPCStateConditionInstanceData;

	FStimulusCompareNPCStateCondition() = default;
	explicit FStimulusCompareNPCStateCondition(const EGenericAICheck InOperator, const EStateTreeCompare InInverts = EStateTreeCompare::Default)
		: bInvert(InInverts == EStateTreeCompare::Invert)
		, Operator(InOperator)
	{}
	
	virtual const UStruct* GetInstanceDataType() const override { return FInstanceDataType::StaticStruct(); }
	UE_API virtual bool TestCondition(FStateTreeExecutionContext& Context) const override;
#if WITH_EDITOR
	UE_API virtual FText GetDescription(const FGuid& ID, FStateTreeDataView InstanceDataView, const IStateTreeBindingLookup& BindingLookup, EStateTreeNodeFormatting Formatting = EStateTreeNodeFormatting::Text) const override;
#endif

	UPROPERTY(EditAnywhere, Category = "Condition")
	bool bInvert = false;

	UPROPERTY(EditAnywhere, Category = "Condition", meta = (InvalidEnumValues = "IsTrue"))
	EGenericAICheck Operator = EGenericAICheck::Equal;
};


UCLASS()
class CAPTAINTOAD_API UCT_STC_StimulusComparisons : public UStateTreeConditionBlueprintBase
{
	GENERATED_BODY()
	
};
