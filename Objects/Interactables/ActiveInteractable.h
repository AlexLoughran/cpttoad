#pragma once

#include "CoreMinimal.h"
#include "InteractableBase.h"
#include "ActiveInteractable.generated.h"

UCLASS()
class CAPTAINTOAD_API AActiveInteractable : public AInteractableBase
{
	GENERATED_BODY()

public:
	AActiveInteractable();

	virtual void Interact(AActor* InteractingActor) override;

protected:

	// Tracks the state of the interactable (open/closed, on/off, etc.)
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Interactable")
	bool bIsActive = false;

	// Blueprint event for when the state changes
	UFUNCTION(BlueprintImplementableEvent, Category="Interactable")
	void OnStateChanged(bool bNewState);
};
