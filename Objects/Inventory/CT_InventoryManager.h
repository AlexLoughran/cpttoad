#pragma once
#include "CoreMinimal.h"
#include "CT_InventoryManager.generated.h"

class UCT_InventoryItem;

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class CAPTAINTOAD_API UCT_InventoryManager : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	UCT_InventoryManager();
	
	UPROPERTY(BlueprintReadOnly)
	TArray<UCT_InventoryItem*> Items;

	UFUNCTION(BlueprintCallable, Category="Item")
	void AddItem(UCT_InventoryItem* itemToAdd);

	UFUNCTION(BlueprintCallable, Category="Item")
	void RemoveItem(UCT_InventoryItem* itemToRemove);

	UFUNCTION(BlueprintCallable, Category="Item")
	void LogItems();

	UFUNCTION(BlueprintCallable, Category="Item")
	bool HasItem(UCT_InventoryItem* itemToCheck);

};
