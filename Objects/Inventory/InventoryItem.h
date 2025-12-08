#pragma once
#include "Engine/DataAsset.h"
#include "InventoryItem.generated.h"

UCLASS(BlueprintType, Blueprintable)
class CAPTAINTOAD_API UInventoryItem : public UDataAsset 
{
	GENERATED_BODY()

public:
	UInventoryItem();
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="Item")
	FText ItemName;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Item")
	FName ItemID;  
};
