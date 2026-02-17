// Fill out your copyright notice in the Description page of Project Settings.


#include "CT_AbilitySystemHelperComponent.h"

#include "AbilitySystemGlobals.h"
#include "CT_AbilitySystemComponent.h"
#include "Attributes/CT_AttributeSet.h"
#include "CaptainToad/NPC/CT_CharacterNPC.h"
#include "CaptainToad/Player/CT_CharacterPlayer.h"
#include "CaptainToad/Player/CT_PlayerState.h"

DEFINE_LOG_CATEGORY(LogACT_AbilitySystemHelperComponent);

void UCT_AbilitySystemHelperComponent::BeginPlay()
{
	Super::BeginPlay();
	
//	ensure(SetASCandReplication());
//	AddDefaultAbilityElements();
}

void UCT_AbilitySystemHelperComponent::AddDefaultAbilityElements()
{
	if (GetOwnerRole() == ROLE_Authority && IsValid(AbilitySystemComponent))
	{
		// Add the Abilities
		for (const FCTDefaultAbilityInfo& AbilityInfo : DefaultAbilityInfo)
		{
			FGameplayAbilitySpec AbilitySpec(AbilityInfo.AbilityType, 1, -1, AbilitySystemComponent->GetAvatarActor());
			AbilitySpec.GetDynamicSpecSourceTags().AddTag(AbilityInfo.InputTag);
			AbilitySystemComponent->GiveAbility(AbilitySpec);
		}

		// Add the Effects
		FGameplayEffectContextHandle EffectContext = AbilitySystemComponent->MakeEffectContext();
		EffectContext.AddSourceObject(AbilitySystemComponent->GetAvatarActor());

		for (const TSubclassOf<UGameplayEffect>& Effect : DefaultEffects)
		{
			FGameplayEffectSpecHandle EffectSpec = AbilitySystemComponent->MakeOutgoingSpec(Effect, 1, EffectContext);
			if (EffectSpec.IsValid())
			{
				FActiveGameplayEffectHandle ActiveGEHandle = AbilitySystemComponent->ApplyGameplayEffectSpecToTarget(*EffectSpec.Data.Get(), AbilitySystemComponent.Get());
			}
		}

		// Add the Attributes
		for (const FCTDefaultAttributeInfo& AttributeInfo : DefaultAttributeInfo)
		{
			UCT_AttributeSet* NewSet = NewObject<UCT_AttributeSet>(AbilitySystemComponent->GetOwner(), AttributeInfo.AttributeSetType);
			AbilitySystemComponent->AddAttributeSetSubobject(NewSet);

			// @CT TODO:
			// I don't like that there's nothing verifying that this GE is meant to affect the Attribute Set it's partnered with 
			FGameplayEffectSpecHandle NewHandle = AbilitySystemComponent->MakeOutgoingSpec(AttributeInfo.EffectsToSetDefaultAttributeValues, 1, EffectContext);
			if (NewHandle.IsValid())
			{
				FActiveGameplayEffectHandle ActiveGEHandle = AbilitySystemComponent->ApplyGameplayEffectSpecToTarget(*NewHandle.Data.Get(), AbilitySystemComponent.Get());
			}
		}
	}
}

bool UCT_AbilitySystemHelperComponent::SetASCandReplication()
{
	if (ACT_CharacterPlayer* OwnerCP = Cast<ACT_CharacterPlayer>(GetOwner()))
	{
		if (AbilitySystemComponent = OwnerCP->GetCTAbilitySystemComponent())
		{
			AbilitySystemComponent->SetReplicationMode(EGameplayEffectReplicationMode::Mixed);
			return true;
		}
	}
	else if (ACT_CharacterNPC* OwnerNPC = Cast<ACT_CharacterNPC>(GetOwner()))
	{
		if (AbilitySystemComponent = OwnerNPC->GetCTAbilitySystemComponent())
		{
			AbilitySystemComponent->SetReplicationMode(EGameplayEffectReplicationMode::Minimal);
			return true;
		}
	}
	else
	{
		UE_LOG(LogACT_AbilitySystemHelperComponent, Error, TEXT("%s does not have an Ability System Component that is accessible to the Ability System Helper Component"), *GetOwner()->GetName());
		
		FString TestMsg = FString::Printf(TEXT("%s does not have an Ability System Component"),*GetOwner()->GetName());
		GEngine->AddOnScreenDebugMessage(INDEX_NONE, 60.0f, FColor::Red, TestMsg);

		return false;
	}
	return false;
}

UCT_AbilitySystemComponent* UCT_AbilitySystemHelperComponent::GetCTAbilitySystemComponent()
{
	if (AActor* ActorOwner = GetOwner())
	{
		if (ACT_CharacterPlayer* Player = Cast<ACT_CharacterPlayer>(ActorOwner))
		{
			return Player->GetCTAbilitySystemComponent();
		}
		if (ACT_CharacterNPC* NPC = Cast<ACT_CharacterNPC>(ActorOwner))
		{
			return NPC->GetCTAbilitySystemComponent();
		}
	}

	return nullptr;
}
