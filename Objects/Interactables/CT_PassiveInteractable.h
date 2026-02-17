#pragma once

#include "CoreMinimal.h"
#include "CT_InteractableBase.h"
#include "CT_PassiveInteractable.generated.h"

UCLASS()
class CAPTAINTOAD_API ACT_PassiveInteractable : public ACT_InteractableBase
{
	GENERATED_BODY()

public:
	ACT_PassiveInteractable();

	// Passive items usually disappear once interacted with
	virtual void Interact(AActor* InteractingActor) override;

protected:
	// Optional: Blueprint event before destruction
	UFUNCTION(BlueprintImplementableEvent, Category="Interactable")
	void OnConsumed(AActor* InteractingActor);

};
