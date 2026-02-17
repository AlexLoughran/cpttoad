// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayEffectTypes.h"
#include "CaptainToad/Data/CT_DataTypes.h"
#include "Perception/AIPerceptionComponent.h"

#include "CT_NPCPerceptionComponent.generated.h"

class UCT_NPCManagerSubsystem;
class UAISenseConfig_Damage;
class UAISenseConfig_Hearing;
class UAISenseConfig_Sight;
class UAISenseConfig_Touch;
class UCT_Perception_AttributeSet;
class UCT_AbilitySystemHelperComponent;

DECLARE_LOG_CATEGORY_EXTERN(LogACT_Perception, Error, All);
//Stimulus Update
//DECLARE_DELEGATE_OneParam(FOnPrimaryTargetStimulusChanged, FCTStimulusUpdateResult& /* StimulusUpdate */);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnPrimaryTargetStimulusChanged, FCTStimulusUpdateResult, StimulusUpdate);

//Change in Perception Values
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnPerceptionDamageEnabledChangeSignature, float, NewValue, float, OldValue);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnPerceptionDamageMaxAgeChangeSignature, float, NewValue, float, OldValue);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnPerceptionTouchEnabledChangeSignature, float, NewValue, float, OldValue);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnPerceptionTouchMaxAgeChangeSignature, float, NewValue, float, OldValue);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnPerceptionSightEnabledChangeSignature, float, NewValue, float, OldValue);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnPerceptionSightMaxAgeChangeSignature, float, NewValue, float, OldValue);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnPerceptionSightSightRadiusChangeSignature, float, NewValue, float, OldValue);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnPerceptionSightLoseSightRadiusChangeSignature, float, NewValue, float, OldValue);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnPerceptionSightVisionAngleDegreesChangeSignature, float, NewValue, float, OldValue);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnPerceptionSightAutoSuccessRangeChangeSignature, float, NewValue, float, OldValue);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnPerceptionSightPOVBackwardOffsetChangeSignature, float, NewValue, float, OldValue);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnPerceptionSightNearClippingRadiusChangeSignature, float, NewValue, float, OldValue);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnPerceptionHearingEnabledChangeSignature, float, NewValue, float, OldValue);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnPerceptionHearingMaxAgeChangeSignature, float, NewValue, float, OldValue);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnPerceptionHearingHearingRangeChangeSignature, float, NewValue, float, OldValue);

UCLASS()
class CAPTAINTOAD_API UCT_NPCPerceptionComponent : public UAIPerceptionComponent
{
	GENERATED_BODY()

public:
	// Functions: ----------------------------------------------------------------------------------------------///
	UCT_NPCPerceptionComponent();
	virtual void BeginPlay() override;

	void SetupPerceptionComponent(UCT_AbilitySystemHelperComponent* AbilitySystemHelper);
	FCTPerceptionStimulus CreatePerceptionStimulusFromUpdateInfo(const FActorPerceptionUpdateInfo& PerceptionUpdateInfo);
	
	void SetHearingConfig();
	void SetSightConfig();
	void SetTouchConfig();
	void SetDamageConfig();
	void StartUpConfiguration();
	
	virtual void HandleExpiredStimulus(FAIStimulus& StimulusStore) override;

	UFUNCTION(BlueprintCallable)
	void UpdateActiveSenses(TSubclassOf<UAISense> Sense, bool bActive);

	// Properties: --------------------------------------------------------------------------------------------///

	TObjectPtr<UCT_NPCManagerSubsystem> NPCManager;

	UPROPERTY(BlueprintAssignable)
	FOnPrimaryTargetStimulusChanged OnPrimaryTargetStimulusChanged;
	
	UPROPERTY(BlueprintReadOnly)
	FCTPerceptionStimulus TargetPerceptionStimulus;

	UPROPERTY(BlueprintAssignable, Category = "Attributes|Perception")
	FOnPerceptionDamageEnabledChangeSignature OnPerceptionDamageEnabledChange;
    UPROPERTY(BlueprintAssignable, Category = "Attributes|Perception")
	FOnPerceptionDamageMaxAgeChangeSignature OnPerceptionDamageMaxAgeChange;
    UPROPERTY(BlueprintAssignable, Category = "Attributes|Perception")
	FOnPerceptionTouchEnabledChangeSignature OnPerceptionTouchEnabledChange;
    UPROPERTY(BlueprintAssignable, Category = "Attributes|Perception")
	FOnPerceptionTouchMaxAgeChangeSignature OnPerceptionTouchMaxAgeChange;
    UPROPERTY(BlueprintAssignable, Category = "Attributes|Perception")
	FOnPerceptionSightEnabledChangeSignature OnPerceptionSightEnabledChange;
    UPROPERTY(BlueprintAssignable, Category = "Attributes|Perception")
	FOnPerceptionSightMaxAgeChangeSignature OnPerceptionSightMaxAgeChange;
    UPROPERTY(BlueprintAssignable, Category = "Attributes|Perception")
	FOnPerceptionSightSightRadiusChangeSignature OnPerceptionSightSightRadiusChange;
    UPROPERTY(BlueprintAssignable, Category = "Attributes|Perception")
	FOnPerceptionSightLoseSightRadiusChangeSignature OnPerceptionSightLoseSightRadiusChange;
    UPROPERTY(BlueprintAssignable, Category = "Attributes|Perception")
	FOnPerceptionSightVisionAngleDegreesChangeSignature OnPerceptionSightVisionAngleDegreesChange;
    UPROPERTY(BlueprintAssignable, Category = "Attributes|Perception")
	FOnPerceptionSightAutoSuccessRangeChangeSignature OnPerceptionSightAutoSuccessRangeChange;
    UPROPERTY(BlueprintAssignable, Category = "Attributes|Perception")
	FOnPerceptionSightPOVBackwardOffsetChangeSignature OnPerceptionSightPOVBackwardOffsetChange;
    UPROPERTY(BlueprintAssignable, Category = "Attributes|Perception")
	FOnPerceptionSightNearClippingRadiusChangeSignature OnPerceptionSightNearClippingRadiusChange;
    UPROPERTY(BlueprintAssignable, Category = "Attributes|Perception")
	FOnPerceptionHearingEnabledChangeSignature OnPerceptionHearingEnabledChange;
    UPROPERTY(BlueprintAssignable, Category = "Attributes|Perception")
	FOnPerceptionHearingMaxAgeChangeSignature OnPerceptionHearingMaxAgeChange;
    UPROPERTY(BlueprintAssignable, Category = "Attributes|Perception")
	FOnPerceptionHearingHearingRangeChangeSignature OnPerceptionHearingHearingRangeChange;
	

protected:
	// Functions: ----------------------------------------------------------------------------------------------///
	UFUNCTION()
	void FilterIncomingPerceptionInfo(const FActorPerceptionUpdateInfo& UpdateInfo);

	void PerceptionDamageEnabledDelegate(const FOnAttributeChangeData& Data);
	void PerceptionDamageMaxAgeDelegate(const FOnAttributeChangeData& Data);
	void PerceptionTouchEnabledDelegate(const FOnAttributeChangeData& Data);
	void PerceptionTouchMaxAgeDelegate(const FOnAttributeChangeData& Data);
	void PerceptionSightEnabledDelegate(const FOnAttributeChangeData& Data);
	void PerceptionSightMaxAgeDelegate(const FOnAttributeChangeData& Data);
	void PerceptionSightSightRadiusDelegate(const FOnAttributeChangeData& Data);
	void PerceptionSightLoseSightRadiusDelegate(const FOnAttributeChangeData& Data);
	void PerceptionSightVisionAngleDegreesDelegate(const FOnAttributeChangeData& Data);
	void PerceptionSightAutoSuccessRangeDelegate(const FOnAttributeChangeData& Data);
	void PerceptionSightPOVBackwardOffsetDelegate(const FOnAttributeChangeData& Data);
	void PerceptionSightNearClippingRadiusDelegate(const FOnAttributeChangeData& Data);
	void PerceptionHearingEnabledDelegate(const FOnAttributeChangeData& Data);
	void PerceptionHearingMaxAgeDelegate(const FOnAttributeChangeData& Data);
	void PerceptionHearingHearingRangeDelegate(const FOnAttributeChangeData& Data);
	

	// Properties: ----------------------------------------------------------------------------------------------///

	const UCT_Perception_AttributeSet* PerceptionAttributeSet;
	
	UPROPERTY()
	TObjectPtr<UAISenseConfig_Sight> SightConfig;

	UPROPERTY()
	TObjectPtr<UAISenseConfig_Damage> DamageConfig;

	UPROPERTY()
	TObjectPtr<UAISenseConfig_Hearing> HearingConfig;

	UPROPERTY()
	TObjectPtr<UAISenseConfig_Touch> TouchConfig;

	bool bBoundDelegate = false;
};
