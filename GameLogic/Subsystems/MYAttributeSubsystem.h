#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "GameplayEffectTypes.h"
#include "MyAttributeSubsystem.generated.h"

USTRUCT()
struct FSavedAttributes
{
    GENERATED_BODY()

    UPROPERTY()
    TMap<FGameplayAttribute, float> AttributeValues;
};

UCLASS()
class CAPTAINTOAD_API UMyAttributeSubsystem : public UGameInstanceSubsystem
{
    GENERATED_BODY()

public:
    UFUNCTION(BlueprintCallable)
    void SaveAttributes(UAbilitySystemComponent* ASC);

    UFUNCTION(BlueprintCallable)
    void RestoreAttributes(UAbilitySystemComponent* ASC);

private:
    FSavedAttributes Saved;
};
