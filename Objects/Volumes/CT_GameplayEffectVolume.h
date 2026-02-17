// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CT_TriggerVolume.h"
#include "CaptainToad/Abilities/CT_AbilitySystemComponent.h"
#include "CT_GameplayEffectVolume.generated.h"

DECLARE_LOG_CATEGORY_EXTERN(LogGameplayEffectVolume, Log, All);


struct FGameplayEffectSpecHandle;
class UGameplayEffect;

UCLASS(Blueprintable, BlueprintType)
class CAPTAINTOAD_API ACT_GameplayEffectVolume : public ACT_TriggerVolume
{
	GENERATED_BODY()

public:
// Functions --------------------------------------------------------------------------------------------------///

	UFUNCTION(BlueprintCallable, Category = "Abilities")
	void RemoveEffectList(AActor* TargetActor, const TArray<TSubclassOf<UGameplayEffect>>& EffectList);

	UFUNCTION(BlueprintCallable, Category = "Abilities")
	void ApplyEffectList(AActor* TargetActor, const TArray<TSubclassOf<UGameplayEffect>>& EffectList);
	
// Properties --------------------------------------------------------------------------------------------------///
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<TSubclassOf<UGameplayEffect>> OnEnterEffectList;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<TSubclassOf<UGameplayEffect>> OnExitEffectList;

protected:
	// Functions --------------------------------------------------------------------------------------------------///
	void ApplyEffect(AActor* TargetActor, const TSubclassOf<UGameplayEffect>& Effect);
	void RemoveEffect(AActor* TargetActor, const TSubclassOf<UGameplayEffect>& Effect);
	bool ValidateEffectAndActor(AActor* TargetActor, const TSubclassOf<UGameplayEffect>& Effect, UCT_AbilitySystemComponent*& AbilitySystemComponent);

	// Properties --------------------------------------------------------------------------------------------------///

	
};
