#pragma once

#include "CoreMinimal.h"
#include "CT_InteractableBase.h"
#include "CT_ActiveInteractable.generated.h"

UCLASS()
class CAPTAINTOAD_API ACT_ActiveInteractable : public ACT_InteractableBase
{
	GENERATED_BODY()

public:
	ACT_ActiveInteractable();

	virtual void Interact(AActor* InteractingActor) override;

protected:

	// Tracks the state of the interactable (open/closed, on/off, etc.)
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Interactable")
	bool bIsActive = false;

	// Blueprint event for when the state changes
	UFUNCTION(BlueprintImplementableEvent, Category="Interactable")
	void OnStateChanged(bool bNewState);
};
