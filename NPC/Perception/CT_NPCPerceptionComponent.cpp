// Fill out your copyright notice in the Description page of Project Settings.


#include "CT_NPCPerceptionComponent.h"

#include "AIController.h"
#include "CaptainToad/Abilities/CT_AbilitySystemComponent.h"
#include "CaptainToad/Abilities/CT_AbilitySystemHelperComponent.h"
#include "CaptainToad/Abilities/Attributes/CT_Perception_AttributeSet.h"
#include "CaptainToad/GameLogic/Subsystems/CT_NPCManagerSubsystem.h"
#include "CaptainToad/NPC/CT_CharacterNPC.h"
#include "Perception/AISenseConfig_Damage.h"
#include "Perception/AISenseConfig_Hearing.h"
#include "Perception/AISenseConfig_Sight.h"
#include "Perception/AISenseConfig_Touch.h"
#include "Perception/AISense_Touch.h"
#include "Perception/AISense.h"

DEFINE_LOG_CATEGORY(LogACT_Perception)

UCT_NPCPerceptionComponent::UCT_NPCPerceptionComponent()
{
	HearingConfig = CreateDefaultSubobject<UAISenseConfig_Hearing>(TEXT("Hearing Sense Config"));
	SightConfig = CreateDefaultSubobject<UAISenseConfig_Sight>(TEXT("Sight Sense Config"));
	TouchConfig = CreateDefaultSubobject<UAISenseConfig_Touch>(TEXT("Touch Sense Config"));
	DamageConfig = CreateDefaultSubobject<UAISenseConfig_Damage>(TEXT("Damage Sense Config"));
}

void UCT_NPCPerceptionComponent::SetupPerceptionComponent(UCT_AbilitySystemHelperComponent* AbilitySystemHelper)
{
	FString TestMsg = FString::Printf(TEXT("Setup the Perception Component"));
	GEngine->AddOnScreenDebugMessage(INDEX_NONE, 60.0f, FColor::Red, TestMsg);

	NPCManager = GetWorld()->GetSubsystem<UCT_NPCManagerSubsystem>();
	check(IsValid(NPCManager));

	OnTargetPerceptionInfoUpdated.AddDynamic(this, &UCT_NPCPerceptionComponent::FilterIncomingPerceptionInfo);
	
	if (IsValid(AbilitySystemHelper))
 	{
 		if (UCT_AbilitySystemComponent* ASC = AbilitySystemHelper->GetCTAbilitySystemComponent())
 		{
 			PerceptionAttributeSet = ASC->GetSet<UCT_Perception_AttributeSet>();
 
 			if (PerceptionAttributeSet && !bBoundDelegate)
 			{
 				ASC->GetGameplayAttributeValueChangeDelegate(PerceptionAttributeSet->GetDamage_EnabledAttribute()).AddUObject(this, &UCT_NPCPerceptionComponent::PerceptionDamageEnabledDelegate);
 				ASC->GetGameplayAttributeValueChangeDelegate(PerceptionAttributeSet->GetDamage_MaxAgeAttribute()).AddUObject(this, &UCT_NPCPerceptionComponent::PerceptionDamageMaxAgeDelegate);
 				ASC->GetGameplayAttributeValueChangeDelegate(PerceptionAttributeSet->GetTouch_EnabledAttribute()).AddUObject(this, &UCT_NPCPerceptionComponent::PerceptionTouchEnabledDelegate);
 				ASC->GetGameplayAttributeValueChangeDelegate(PerceptionAttributeSet->GetTouch_MaxAgeAttribute()).AddUObject(this, &UCT_NPCPerceptionComponent::PerceptionTouchMaxAgeDelegate);
 				ASC->GetGameplayAttributeValueChangeDelegate(PerceptionAttributeSet->GetSight_EnabledAttribute()).AddUObject(this, &UCT_NPCPerceptionComponent::PerceptionSightEnabledDelegate);
 				ASC->GetGameplayAttributeValueChangeDelegate(PerceptionAttributeSet->GetSight_MaxAgeAttribute()).AddUObject(this, &UCT_NPCPerceptionComponent::PerceptionSightMaxAgeDelegate);
 				ASC->GetGameplayAttributeValueChangeDelegate(PerceptionAttributeSet->GetSight_SightRadiusAttribute()).AddUObject(this, &UCT_NPCPerceptionComponent::PerceptionSightSightRadiusDelegate);
 				ASC->GetGameplayAttributeValueChangeDelegate(PerceptionAttributeSet->GetSight_LoseSightRadiusAttribute()).AddUObject(this, &UCT_NPCPerceptionComponent::PerceptionSightLoseSightRadiusDelegate);
 				ASC->GetGameplayAttributeValueChangeDelegate(PerceptionAttributeSet->GetSight_VisionAngleDegreesAttribute()).AddUObject(this, &UCT_NPCPerceptionComponent::PerceptionSightVisionAngleDegreesDelegate);
 				ASC->GetGameplayAttributeValueChangeDelegate(PerceptionAttributeSet->GetSight_AutoSuccessRangeAttribute()).AddUObject(this, &UCT_NPCPerceptionComponent::PerceptionSightAutoSuccessRangeDelegate);
 				ASC->GetGameplayAttributeValueChangeDelegate(PerceptionAttributeSet->GetSight_POVBackwardOffsetAttribute()).AddUObject(this, &UCT_NPCPerceptionComponent::PerceptionSightPOVBackwardOffsetDelegate);
 				ASC->GetGameplayAttributeValueChangeDelegate(PerceptionAttributeSet->GetSight_NearClippingRadiusAttribute()).AddUObject(this, &UCT_NPCPerceptionComponent::PerceptionSightNearClippingRadiusDelegate);
 				ASC->GetGameplayAttributeValueChangeDelegate(PerceptionAttributeSet->GetHearing_EnabledAttribute()).AddUObject(this, &UCT_NPCPerceptionComponent::PerceptionHearingEnabledDelegate);
 				ASC->GetGameplayAttributeValueChangeDelegate(PerceptionAttributeSet->GetHearing_MaxAgeAttribute()).AddUObject(this, &UCT_NPCPerceptionComponent::PerceptionHearingMaxAgeDelegate);
 				ASC->GetGameplayAttributeValueChangeDelegate(PerceptionAttributeSet->GetHearing_HearingRangeAttribute()).AddUObject(this, &UCT_NPCPerceptionComponent::PerceptionHearingHearingRangeDelegate);
 
 				bBoundDelegate = true;
 
 				StartUpConfiguration();
 			}
 		}
 	}
}

void UCT_NPCPerceptionComponent::BeginPlay()
{
	Super::BeginPlay();

	// UpdateActiveSenses()

}

void UCT_NPCPerceptionComponent::FilterIncomingPerceptionInfo(const FActorPerceptionUpdateInfo& PerceptionUpdateInfo)
{
	if (PerceptionUpdateInfo.Stimulus.WasSuccessfullySensed() || PerceptionUpdateInfo.Stimulus.Type == UAISense::GetSenseID<UAISense_Sight>())
	{
		FCTPerceptionStimulus CandidatePerceptionStimulus = CreatePerceptionStimulusFromUpdateInfo(PerceptionUpdateInfo);
		FCTStimulusUpdateResult StimulusUpdateResult = NPCManager->HandleNPCUpdateStimulusTargets(this, CandidatePerceptionStimulus);

		OnPrimaryTargetStimulusChanged.Broadcast(StimulusUpdateResult);
	}
}

void UCT_NPCPerceptionComponent::HandleExpiredStimulus(FAIStimulus& StimulusStore)
{
	Super::HandleExpiredStimulus(StimulusStore);

	GEngine->AddOnScreenDebugMessage(INDEX_NONE, 2.0f, FColor::Red, TEXT("Expired Stimulus"));
}

void UCT_NPCPerceptionComponent::UpdateActiveSenses(TSubclassOf<UAISense> Sense, bool bActive)
{
	if (IsValid(Sense) && Sense != UAISense::StaticClass())
	{
		FAISenseID ID_Example = UAISense::GetSenseID(Sense);
		UpdatePerceptionAllowList(ID_Example, bActive);
	}
}

FCTPerceptionStimulus UCT_NPCPerceptionComponent::CreatePerceptionStimulusFromUpdateInfo(const FActorPerceptionUpdateInfo& PerceptionUpdateInfo)
{
	FCTPerceptionStimulus PerceptionStimulus;

	PerceptionStimulus.Stimulus = PerceptionUpdateInfo.Stimulus;
	PerceptionStimulus.SourceActor = PerceptionUpdateInfo.Target.Get();
	PerceptionStimulus.bNewStimulus = true;

	return PerceptionStimulus;
}

void UCT_NPCPerceptionComponent::SetHearingConfig()
{
	HearingConfig->SetMaxAge(PerceptionAttributeSet->GetHearing_MaxAge());
	HearingConfig->HearingRange = PerceptionAttributeSet->GetHearing_HearingRange();
	HearingConfig->DetectionByAffiliation.bDetectEnemies = true;
	HearingConfig->DetectionByAffiliation.bDetectNeutrals = true;
	HearingConfig->DetectionByAffiliation.bDetectFriendlies = false;

	RequestStimuliListenerUpdate();
}

void UCT_NPCPerceptionComponent::SetSightConfig()
{
	SightConfig->SetMaxAge(PerceptionAttributeSet->GetSight_MaxAge());
	SightConfig->SightRadius = PerceptionAttributeSet->GetSight_SightRadius();
	SightConfig->LoseSightRadius = PerceptionAttributeSet->GetSight_LoseSightRadius();
	SightConfig->PeripheralVisionAngleDegrees = PerceptionAttributeSet->GetSight_VisionAngleDegrees();
	SightConfig->AutoSuccessRangeFromLastSeenLocation = PerceptionAttributeSet->GetSight_AutoSuccessRange();
	SightConfig->PointOfViewBackwardOffset = PerceptionAttributeSet->GetSight_POVBackwardOffset();
	SightConfig->NearClippingRadius = PerceptionAttributeSet->GetSight_NearClippingRadius();
	SightConfig->DetectionByAffiliation.bDetectEnemies = true;
	SightConfig->DetectionByAffiliation.bDetectNeutrals = true;
	SightConfig->DetectionByAffiliation.bDetectFriendlies = false;
	
	RequestStimuliListenerUpdate();
}

void UCT_NPCPerceptionComponent::SetTouchConfig()
{
	TouchConfig->SetMaxAge(PerceptionAttributeSet->GetTouch_MaxAge());
	
	RequestStimuliListenerUpdate();
}

void UCT_NPCPerceptionComponent::SetDamageConfig()
{
	DamageConfig->SetMaxAge(PerceptionAttributeSet->GetDamage_MaxAge());
	
	RequestStimuliListenerUpdate();
}

void UCT_NPCPerceptionComponent::StartUpConfiguration()
{
	SetHearingConfig();
	SetSightConfig();
	SetTouchConfig();
	SetDamageConfig();
	
	ConfigureSense(*HearingConfig);
	ConfigureSense(*SightConfig);
	ConfigureSense(*TouchConfig);
	ConfigureSense(*DamageConfig);

	SetSenseEnabled(UAISense_Hearing::StaticClass(), true);
	SetSenseEnabled(UAISense_Sight::StaticClass(), true);
	SetSenseEnabled(UAISense_Touch::StaticClass(), true);
	SetSenseEnabled(UAISense_Damage::StaticClass(), true);

	RequestStimuliListenerUpdate();
}

void UCT_NPCPerceptionComponent::PerceptionDamageEnabledDelegate(const FOnAttributeChangeData& Data)
{
	if (Data.NewValue != Data.OldValue)
	{
		if (Data.NewValue == 0.0f)
		{
			SetSenseEnabled(UAISense_Damage::StaticClass(), false);
		}
		else
		{
			SetSenseEnabled(UAISense_Damage::StaticClass(), true);
		}
		OnPerceptionDamageEnabledChange.Broadcast(Data.NewValue, Data.OldValue);
	}
}

void UCT_NPCPerceptionComponent::PerceptionTouchEnabledDelegate(const FOnAttributeChangeData& Data)
{
	if (Data.NewValue != Data.OldValue)
	{
		if (Data.NewValue == 0.0f)
		{
			SetSenseEnabled(UAISense_Touch::StaticClass(), false);
		}
		else
		{
			SetSenseEnabled(UAISense_Touch::StaticClass(), true);
		}
		OnPerceptionTouchEnabledChange.Broadcast(Data.NewValue, Data.OldValue);
	}
}

void UCT_NPCPerceptionComponent::PerceptionSightEnabledDelegate(const FOnAttributeChangeData& Data)
{
	if (Data.NewValue != Data.OldValue)
	{
		if (Data.NewValue == 0.0f)
		{
			SetSenseEnabled(UAISense_Sight::StaticClass(), false);
		}
		else
		{
			SetSenseEnabled(UAISense_Sight::StaticClass(), true);
		}
		OnPerceptionSightEnabledChange.Broadcast(Data.NewValue, Data.OldValue);
	}
}
void UCT_NPCPerceptionComponent::PerceptionHearingEnabledDelegate(const FOnAttributeChangeData& Data)
{
	if (Data.NewValue != Data.OldValue)
	{
		if (Data.NewValue == 0.0f)
		{
			SetSenseEnabled(UAISense_Hearing::StaticClass(), false);
		}
		else
		{
			SetSenseEnabled(UAISense_Hearing::StaticClass(), true);
		}
		OnPerceptionHearingEnabledChange.Broadcast(Data.NewValue, Data.OldValue);
	}
}

void UCT_NPCPerceptionComponent::PerceptionDamageMaxAgeDelegate(const FOnAttributeChangeData& Data)
{
	OnPerceptionDamageMaxAgeChange.Broadcast(Data.NewValue, Data.OldValue);
	SetDamageConfig();
	ConfigureSense(*DamageConfig);
}

void UCT_NPCPerceptionComponent::PerceptionTouchMaxAgeDelegate(const FOnAttributeChangeData& Data)
{
	OnPerceptionTouchMaxAgeChange.Broadcast(Data.NewValue, Data.OldValue);
	SetTouchConfig();
	ConfigureSense(*TouchConfig);
}

void UCT_NPCPerceptionComponent::PerceptionSightMaxAgeDelegate(const FOnAttributeChangeData& Data)
{
	OnPerceptionSightMaxAgeChange.Broadcast(Data.NewValue, Data.OldValue);
	SetSightConfig();
	ConfigureSense(*SightConfig);
}

void UCT_NPCPerceptionComponent::PerceptionSightSightRadiusDelegate(const FOnAttributeChangeData& Data)
{
	OnPerceptionSightSightRadiusChange.Broadcast(Data.NewValue, Data.OldValue);
	SetSightConfig();
	ConfigureSense(*SightConfig);
}

void UCT_NPCPerceptionComponent::PerceptionSightLoseSightRadiusDelegate(const FOnAttributeChangeData& Data)
{
	OnPerceptionSightLoseSightRadiusChange.Broadcast(Data.NewValue, Data.OldValue);
	SetSightConfig();
	ConfigureSense(*SightConfig);
}

void UCT_NPCPerceptionComponent::PerceptionSightVisionAngleDegreesDelegate(const FOnAttributeChangeData& Data)
{
	OnPerceptionSightVisionAngleDegreesChange.Broadcast(Data.NewValue, Data.OldValue);
	SetSightConfig();
	ConfigureSense(*SightConfig);
}

void UCT_NPCPerceptionComponent::PerceptionSightAutoSuccessRangeDelegate(const FOnAttributeChangeData& Data)
{
	OnPerceptionSightAutoSuccessRangeChange.Broadcast(Data.NewValue, Data.OldValue);
	SetSightConfig();
	ConfigureSense(*SightConfig);
}

void UCT_NPCPerceptionComponent::PerceptionSightPOVBackwardOffsetDelegate(const FOnAttributeChangeData& Data)
{
	OnPerceptionSightPOVBackwardOffsetChange.Broadcast(Data.NewValue, Data.OldValue);
	SetSightConfig();
	ConfigureSense(*SightConfig);
}

void UCT_NPCPerceptionComponent::PerceptionSightNearClippingRadiusDelegate(const FOnAttributeChangeData& Data)
{
	OnPerceptionSightNearClippingRadiusChange.Broadcast(Data.NewValue, Data.OldValue);
	SetSightConfig();
	ConfigureSense(*SightConfig);
}

void UCT_NPCPerceptionComponent::PerceptionHearingMaxAgeDelegate(const FOnAttributeChangeData& Data)
{
	OnPerceptionHearingMaxAgeChange.Broadcast(Data.NewValue, Data.OldValue);
	SetHearingConfig();
	ConfigureSense(*HearingConfig);
}

void UCT_NPCPerceptionComponent::PerceptionHearingHearingRangeDelegate(const FOnAttributeChangeData& Data)
{
	OnPerceptionHearingHearingRangeChange.Broadcast(Data.NewValue, Data.OldValue);
	SetHearingConfig();
	ConfigureSense(*HearingConfig);
}
