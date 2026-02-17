// Fill out your copyright notice in the Description page of Project Settings.


#include "CT_STC_StimulusComparisons.h"

#include "Conditions/StateTreeCommonConditions.h"
#include "StateTreeExecutionContext.h"
#include "UObject/EnumProperty.h"
#include "StateTreeNodeDescriptionHelpers.h"
#include "CaptainToad/NPC/CT_NPCController.h"

//#include UE_INLINE_GENERATED_CPP_BY_NAME(StateTreeCommonConditions)

#define LOCTEXT_NAMESPACE "StateTree"

DEFINE_LOG_CATEGORY(LogSTCStimulusComparisons);

namespace UE::StateTree::Conditions
{
	template<typename T>
	bool CompareNumbers(const T Left, const T Right, const EGenericAICheck Operator)
	{
		switch (Operator)
		{
		case EGenericAICheck::Equal:
			return Left == Right;
			break;
		case EGenericAICheck::NotEqual:
			return Left != Right;
			break;
		case EGenericAICheck::Less:
			return Left < Right;
			break;
		case EGenericAICheck::LessOrEqual:
			return Left <= Right;
			break;
		case EGenericAICheck::Greater:
			return Left > Right;
			break;
		case EGenericAICheck::GreaterOrEqual:
			return Left >= Right;
			break;
		default:
			ensureMsgf(false, TEXT("Unhandled operator %d"), Operator);
			return false;
			break;
		}
	}
}
	//----------------------------------------------------------------------//
	//  FStateTreeCompareDistanceCondition
	//----------------------------------------------------------------------//

bool FStimulusCompareNPCStateCondition::TestCondition(FStateTreeExecutionContext& Context) const
{
	const FInstanceDataType& InstanceData = Context.GetInstanceData(*this);

	if (!IsValid(InstanceData.NPCController))
	{
		//UE_LOG(LogSTCStimulusComparisons, Error, TEXT("STC Stimulus Comparison cannot find a valid NPC Controller"));
		return false;
	}

	ECT_NPCBehaviorState Left = InstanceData.TargetBehaviorState;
	ECT_NPCBehaviorState Right = InstanceData.NPCController->GetNPCBehaviorState();

	const UEnum* BehaviorStateEnumPtr = StaticEnum<ECT_NPCBehaviorState>();
	
	//const int Left = static_cast<int>(InstanceData.TargetBehaviorState);
	//const int Right = static_cast<int>(InstanceData.NPCController->GetNPCBehaviorState());
	// const FVector::FReal Left = InstanceData.TargetBehaviorState;
	// const FVector::FReal Right = FMath::Square(InstanceData.Distance);
	// const bool bResult = UE::StateTree::Conditions::CompareNumbers<int>(Left, Right, Operator);
	
	SET_NODE_CUSTOM_TRACE_TEXT(Context, Override, TEXT("%sMatch %s and %s")
		, *UE::StateTree::DescHelpers::GetInvertText(bInvert, EStateTreeNodeFormatting::Text).ToString()
		, *BehaviorStateEnumPtr->GetDisplayValueAsText(Left).ToString()
		, *BehaviorStateEnumPtr->GetDisplayValueAsText(Right).ToString());

	return (Left == Right) ^ bInvert;
}

#if WITH_EDITOR
FText FStimulusCompareNPCStateCondition::GetDescription(const FGuid& ID, FStateTreeDataView InstanceDataView, const IStateTreeBindingLookup& BindingLookup, EStateTreeNodeFormatting Formatting) const
{
	const FInstanceDataType* InstanceData = InstanceDataView.GetPtr<FInstanceDataType>();
	check(InstanceData);

	const UEnum* BehaviorStateEnumPtr = StaticEnum<ECT_NPCBehaviorState>();

	ECT_NPCBehaviorState Left = InstanceData->TargetBehaviorState;
	//ECT_NPCBehaviorState Right = InstanceData->NPCController->GetNPCBehaviorState();

	FText LeftValue = BehaviorStateEnumPtr->GetDisplayValueAsText(Left);
	FText RightValue = LOCTEXT("CompareNPCStateAIController", "Current Behavior State");

	const FText OperatorText = UE::StateTree::DescHelpers::GetOperatorText(Operator, Formatting);
	const FText InvertText = UE::StateTree::DescHelpers::GetInvertText(bInvert, Formatting);

	const FText Format = (Formatting == EStateTreeNodeFormatting::RichText)
			? LOCTEXT("CompareEnumRich", "{EmptyOrNot}{Left} <s>is</> {Right}")
			: LOCTEXT("CompareEnum", "{EmptyOrNot}{Left} is {Right}");

	return FText::FormatNamed(Format,
		TEXT("EmptyOrNot"), InvertText,
		TEXT("Left"),LeftValue,
		TEXT("Right"),RightValue);
}
#endif

