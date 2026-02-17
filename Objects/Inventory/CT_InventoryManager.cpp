#include "CT_InventoryManager.h"
#include "CT_InventoryItem.h"

UCT_InventoryManager::UCT_InventoryManager()
{
}

void UCT_InventoryManager::AddItem(UCT_InventoryItem* itemToAdd)
{
	UE_LOG(LogTemp, Warning, TEXT("Adding Inventory Item Name: %s"), *itemToAdd->ItemName.ToString());
	UE_LOG(LogTemp, Warning, TEXT("Adding Inventory Item ID: %s"), *itemToAdd->ItemID.ToString());

	Items.Add(itemToAdd);
}

void UCT_InventoryManager::RemoveItem(UCT_InventoryItem* itemToRemove)
{
	UE_LOG(LogTemp, Warning, TEXT("Removing Inventory Item Name: %s"), *itemToRemove->ItemName.ToString());
	UE_LOG(LogTemp, Warning, TEXT("Removing Inventory Item ID: %s"), *itemToRemove->ItemID.ToString());

	Items.Remove(itemToRemove);
}

void UCT_InventoryManager::LogItems()
{
	for (UCT_InventoryItem* Item : Items)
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

bool UCT_InventoryManager::HasItem(UCT_InventoryItem* itemToCheck)
{
	if (Items.Contains(itemToCheck))
	{
		return true;
	}
	return false;
}
