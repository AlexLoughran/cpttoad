#include "InventoryManager.h"
#include "InventoryItem.h"

UInventoryManager::UInventoryManager()
{
}

void UInventoryManager::AddItem(UInventoryItem* itemToAdd)
{
	UE_LOG(LogTemp, Warning, TEXT("Adding Inventory Item Name: %s"), *itemToAdd->ItemName.ToString());
	UE_LOG(LogTemp, Warning, TEXT("Adding Inventory Item ID: %s"), *itemToAdd->ItemID.ToString());

	Items.Add(itemToAdd);
}

void UInventoryManager::RemoveItem(UInventoryItem* itemToRemove)
{
	UE_LOG(LogTemp, Warning, TEXT("Removing Inventory Item Name: %s"), *itemToRemove->ItemName.ToString());
	UE_LOG(LogTemp, Warning, TEXT("Removing Inventory Item ID: %s"), *itemToRemove->ItemID.ToString());

	Items.Remove(itemToRemove);
}

void UInventoryManager::LogItems()
{
	for (UInventoryItem* Item : Items)
	{
		if (GEngine)
		{
			GEngine->AddOnScreenDebugMessage(
				-1,
				5.0f,
				FColor::Green,
				FString::Printf(TEXT("Inventory Item Name: %s Inventory Item ID: %s"), *Item->ItemName.ToString(), *Item->ItemID.ToString())
			);
		}
		// UE_LOG(LogTemp, Warning, TEXT("Inventory Item Name: %s"), *Item->ItemName.ToString());
		// UE_LOG(LogTemp, Warning, TEXT("Inventory Item ID: %s"), *Item->ItemID.ToString());
	}
}

bool UInventoryManager::HasItem(UInventoryItem* itemToCheck)
{
	if (Items.Contains(itemToCheck))
	{
		return true;
	}
	return false;
}
