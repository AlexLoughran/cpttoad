#pragma once
#include "Engine/DataAsset.h"
#include "CT_InventoryItem.generated.h"

UCLASS(BlueprintType, Blueprintable)
class CAPTAINTOAD_API UCT_InventoryItem : public UDataAsset 
{
	GENERATED_BODY()

public:
	UCT_InventoryItem();
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="Item")
	FText ItemName;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Item")
	FName ItemID;  
};
