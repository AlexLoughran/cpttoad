// Fill out your copyright notice in the Description page of Project Settings.


#include "CT_GameplayEffectVolume.h"

#include "CaptainToad/Abilities/CT_AbilitySystemComponent.h"
#include "CaptainToad/Abilities/CT_AbilitySystemHelperComponent.h"

DEFINE_LOG_CATEGORY(LogGameplayEffectVolume);

void ACT_GameplayEffectVolume::ApplyEffectList(AActor* TargetActor, const TArray<TSubclassOf<UGameplayEffect>>& EffectList)
{
	for (const TSubclassOf<UGameplayEffect>& Effect : EffectList)
	{
		ApplyEffect(TargetActor, Effect);
	}
}

void ACT_GameplayEffectVolume::RemoveEffectList(AActor* TargetActor, const TArray<TSubclassOf<UGameplayEffect>>& EffectList)
{
	for (const TSubclassOf<UGameplayEffect>& Effect : EffectList)
	{
		RemoveEffect(TargetActor, Effect);
	}
}

void ACT_GameplayEffectVolume::ApplyEffect(AActor* TargetActor, const TSubclassOf<UGameplayEffect>& Effect)
{
	UCT_AbilitySystemComponent* ASC = nullptr;
	if (!(ValidateEffectAndActor(TargetActor, Effect, ASC)))
	{
		return;
	}

	if (!IsValid(ASC))
	{
		return;
	}

	FGameplayEffectContextHandle EffectContext = ASC->MakeEffectContext();
	EffectContext.AddSourceObject(this);
	FGameplayEffectSpecHandle SpecHandle = ASC->MakeOutgoingSpec(Effect, 0, EffectContext);
	FActiveGameplayEffectHandle Handle = ASC->ApplyGameplayEffectSpecToSelf(*SpecHandle.Data.Get());
}

void ACT_GameplayEffectVolume::RemoveEffect(AActor* TargetActor, const TSubclassOf<UGameplayEffect>& Effect)
{
	UCT_AbilitySystemComponent* ASC = nullptr;
	if (!(ValidateEffectAndActor(TargetActor, Effect, ASC)))
	{
		return;
	}

	// Create query for effects with this volume as the source object and the effect class
	FGameplayEffectQuery EffectQuery;
	EffectQuery.EffectSource = this;
	EffectQuery.EffectDefinition = Effect;
	ASC->RemoveActiveEffects(EffectQuery);
}

bool ACT_GameplayEffectVolume::ValidateEffectAndActor(AActor* TargetActor, const TSubclassOf<UGameplayEffect>& Effect, UCT_AbilitySystemComponent*& AbilitySystemComponent)
{
	if (!IsValid(TargetActor) || (!IsValid(Effect)))
	{
		UE_LOG(LogGameplayEffectVolume, Error, TEXT("Gameplay Effect Volume, %s, wasn't able to apply Effect due to invalid data"), *GetName());
		return false;
	}

	if (UCT_AbilitySystemHelperComponent* Helper = Cast<UCT_AbilitySystemHelperComponent>(TargetActor->GetComponentByClass(UCT_AbilitySystemHelperComponent::StaticClass())))
	{
		if (UCT_AbilitySystemComponent* ASC = Helper->GetCTAbilitySystemComponent())
		{
			AbilitySystemComponent = ASC;
			return true;
		}
	}
	UE_LOG(LogGameplayEffectVolume, Error, TEXT("Gameplay Effect Volume, %s, wasn't able to apply Effect due to invalid data"), *GetName());
	return false;
}