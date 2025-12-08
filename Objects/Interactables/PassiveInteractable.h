#pragma once

#include "CoreMinimal.h"
#include "InteractableBase.h"
#include "PassiveInteractable.generated.h"

UCLASS()
class CAPTAINTOAD_API APassiveInteractable : public AInteractableBase
{
	GENERATED_BODY()

public:
	APassiveInteractable();

	// Passive items usually disappear once interacted with
	virtual void Interact(AActor* InteractingActor) override;

protected:
	// Optional: Blueprint event before destruction
	UFUNCTION(BlueprintImplementableEvent, Category="Interactable")
	void OnConsumed(AActor* InteractingActor);

};
