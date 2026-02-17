// Fill out your copyright notice in the Description page of Project Settings.


#include "CT_Perception_AttributeSet.h"

#include "Net/UnrealNetwork.h"


void UCT_Perception_AttributeSet::PreAttributeChange(const FGameplayAttribute& Attribute, float& NewValue)
{
	Super::PreAttributeChange(Attribute, NewValue);

    // Sense Enabled Logic
    // Attributes have to be Floats, here we force them to be booleans
    if (Attribute == GetDamage_EnabledAttribute())
    {
        NewValue = (NewValue != 0) ? 1.0f : 0.0f;
    }
    if (Attribute == GetTouch_EnabledAttribute())
    {
        NewValue = (NewValue != 0) ? 1.0f : 0.0f;
    }
    if (Attribute == GetSight_EnabledAttribute())
    {
        NewValue = (NewValue != 0) ? 1.0f : 0.0f;
    }
    if (Attribute == GetHearing_EnabledAttribute())
    {
        NewValue = (NewValue != 0) ? 1.0f : 0.0f;
    }
}

void UCT_Perception_AttributeSet::PostGameplayEffectExecute(const FGameplayEffectModCallbackData& Data)
{
	Super::PostGameplayEffectExecute(Data);
}

void UCT_Perception_AttributeSet::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

    // --- Damage Attributes ---
    DOREPLIFETIME_CONDITION_NOTIFY(UCT_Perception_AttributeSet, Damage_Enabled, COND_None, REPNOTIFY_Always);
    DOREPLIFETIME_CONDITION_NOTIFY(UCT_Perception_AttributeSet, Damage_MaxAge, COND_None, REPNOTIFY_Always);

    // --- Touch Attributes ---
    DOREPLIFETIME_CONDITION_NOTIFY(UCT_Perception_AttributeSet, Touch_Enabled, COND_None, REPNOTIFY_Always);
    DOREPLIFETIME_CONDITION_NOTIFY(UCT_Perception_AttributeSet, Touch_MaxAge, COND_None, REPNOTIFY_Always);

    // --- Sight Attributes ---
    DOREPLIFETIME_CONDITION_NOTIFY(UCT_Perception_AttributeSet, Sight_Enabled, COND_None, REPNOTIFY_Always);
    DOREPLIFETIME_CONDITION_NOTIFY(UCT_Perception_AttributeSet, Sight_MaxAge, COND_None, REPNOTIFY_Always);
    DOREPLIFETIME_CONDITION_NOTIFY(UCT_Perception_AttributeSet, Sight_SightRadius, COND_None, REPNOTIFY_Always);
    DOREPLIFETIME_CONDITION_NOTIFY(UCT_Perception_AttributeSet, Sight_LoseSightRadius, COND_None, REPNOTIFY_Always);
    DOREPLIFETIME_CONDITION_NOTIFY(UCT_Perception_AttributeSet, Sight_VisionAngleDegrees, COND_None, REPNOTIFY_Always);
    DOREPLIFETIME_CONDITION_NOTIFY(UCT_Perception_AttributeSet, Sight_AutoSuccessRange, COND_None, REPNOTIFY_Always);
    DOREPLIFETIME_CONDITION_NOTIFY(UCT_Perception_AttributeSet, Sight_POVBackwardOffset, COND_None, REPNOTIFY_Always);
    DOREPLIFETIME_CONDITION_NOTIFY(UCT_Perception_AttributeSet, Sight_NearClippingRadius, COND_None, REPNOTIFY_Always);

    // --- Hearing Attributes ---
    DOREPLIFETIME_CONDITION_NOTIFY(UCT_Perception_AttributeSet, Hearing_Enabled, COND_None, REPNOTIFY_Always);
    DOREPLIFETIME_CONDITION_NOTIFY(UCT_Perception_AttributeSet, Hearing_MaxAge, COND_None, REPNOTIFY_Always);
    DOREPLIFETIME_CONDITION_NOTIFY(UCT_Perception_AttributeSet, Hearing_HearingRange, COND_None, REPNOTIFY_Always);
}

void UCT_Perception_AttributeSet::OnRep_Damage_Enabled(const FGameplayAttributeData& OldDamage_Enabled)
{
    GAMEPLAYATTRIBUTE_REPNOTIFY(UCT_Perception_AttributeSet, Damage_Enabled, OldDamage_Enabled);
}

void UCT_Perception_AttributeSet::OnRep_Damage_MaxAge(const FGameplayAttributeData& OldDamage_MaxAge)
{
    GAMEPLAYATTRIBUTE_REPNOTIFY(UCT_Perception_AttributeSet, Damage_MaxAge, OldDamage_MaxAge);
}

// --- Touch Attributes ---

void UCT_Perception_AttributeSet::OnRep_Touch_Enabled(const FGameplayAttributeData& OldTouch_Enabled)
{
    GAMEPLAYATTRIBUTE_REPNOTIFY(UCT_Perception_AttributeSet, Touch_Enabled, OldTouch_Enabled);
}

void UCT_Perception_AttributeSet::OnRep_Touch_MaxAge(const FGameplayAttributeData& OldTouch_MaxAge)
{
    GAMEPLAYATTRIBUTE_REPNOTIFY(UCT_Perception_AttributeSet, Touch_MaxAge, OldTouch_MaxAge);
}

// --- Sight Attributes ---

void UCT_Perception_AttributeSet::OnRep_Sight_Enabled(const FGameplayAttributeData& OldSight_Enabled)
{
    GAMEPLAYATTRIBUTE_REPNOTIFY(UCT_Perception_AttributeSet, Sight_Enabled, OldSight_Enabled);
}

void UCT_Perception_AttributeSet::OnRep_Sight_MaxAge(const FGameplayAttributeData& OldSight_MaxAge)
{
    GAMEPLAYATTRIBUTE_REPNOTIFY(UCT_Perception_AttributeSet, Sight_MaxAge, OldSight_MaxAge);
}

void UCT_Perception_AttributeSet::OnRep_Sight_SightRadius(const FGameplayAttributeData& OldSight_SightRadius)
{
    GAMEPLAYATTRIBUTE_REPNOTIFY(UCT_Perception_AttributeSet, Sight_SightRadius, OldSight_SightRadius);
}

void UCT_Perception_AttributeSet::OnRep_Sight_LoseSightRadius(const FGameplayAttributeData& OldSight_LoseSightRadius)
{
    GAMEPLAYATTRIBUTE_REPNOTIFY(UCT_Perception_AttributeSet, Sight_LoseSightRadius, OldSight_LoseSightRadius);
}

void UCT_Perception_AttributeSet::OnRep_Sight_VisionAngleDegrees(const FGameplayAttributeData& OldSight_VisionAngleDegrees)
{
    GAMEPLAYATTRIBUTE_REPNOTIFY(UCT_Perception_AttributeSet, Sight_VisionAngleDegrees, OldSight_VisionAngleDegrees);
}

void UCT_Perception_AttributeSet::OnRep_Sight_AutoSuccessRange(const FGameplayAttributeData& OldSight_AutoSuccessRange)
{
    GAMEPLAYATTRIBUTE_REPNOTIFY(UCT_Perception_AttributeSet, Sight_AutoSuccessRange, OldSight_AutoSuccessRange);
}

void UCT_Perception_AttributeSet::OnRep_Sight_POVBackwardOffset(const FGameplayAttributeData& OldSight_POVBackwardOffset)
{
    GAMEPLAYATTRIBUTE_REPNOTIFY(UCT_Perception_AttributeSet, Sight_POVBackwardOffset, OldSight_POVBackwardOffset);
}

void UCT_Perception_AttributeSet::OnRep_Sight_NearClippingRadius(const FGameplayAttributeData& OldSight_NearClippingRadius)
{
    GAMEPLAYATTRIBUTE_REPNOTIFY(UCT_Perception_AttributeSet, Sight_NearClippingRadius, OldSight_NearClippingRadius);
}

// --- Hearing Attributes ---

void UCT_Perception_AttributeSet::OnRep_Hearing_Enabled(const FGameplayAttributeData& OldHearing_Enabled)
{
    GAMEPLAYATTRIBUTE_REPNOTIFY(UCT_Perception_AttributeSet, Hearing_Enabled, OldHearing_Enabled);
}

void UCT_Perception_AttributeSet::OnRep_Hearing_MaxAge(const FGameplayAttributeData& OldHearing_MaxAge)
{
    GAMEPLAYATTRIBUTE_REPNOTIFY(UCT_Perception_AttributeSet, Hearing_MaxAge, OldHearing_MaxAge);
}

void UCT_Perception_AttributeSet::OnRep_Hearing_HearingRange(const FGameplayAttributeData& OldHearing_HearingRange)
{
    GAMEPLAYATTRIBUTE_REPNOTIFY(UCT_Perception_AttributeSet, Hearing_HearingRange, OldHearing_HearingRange);
}
