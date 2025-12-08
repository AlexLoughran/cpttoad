#pragma once
#include "CoreMinimal.h"
#include "InventoryManager.generated.h"

class UInventoryItem;

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class CAPTAINTOAD_API UInventoryManager : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	UInventoryManager();
	
	UPROPERTY(BlueprintReadOnly)
	TArray<UInventoryItem*> Items;

	UFUNCTION(BlueprintCallable, Category="Item")
	void AddItem(UInventoryItem* itemToAdd);

	UFUNCTION(BlueprintCallable, Category="Item")
	void RemoveItem(UInventoryItem* itemToRemove);

	UFUNCTION(BlueprintCallable, Category="Item")
	void LogItems();

	UFUNCTION(BlueprintCallable, Category="Item")
	bool HasItem(UInventoryItem* itemToCheck);

};
