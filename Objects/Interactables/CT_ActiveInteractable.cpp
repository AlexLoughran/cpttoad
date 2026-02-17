#include "CT_ActiveInteractable.h"

ACT_ActiveInteractable::ACT_ActiveInteractable()
{
	// Active interactables have state (door open/closed, switch toggled)
}

void ACT_ActiveInteractable::Interact(AActor* InteractingActor)
{
	// Trigger base blueprint logic
	Super::Interact(InteractingActor);

	// Toggle the active state
	bIsActive = !bIsActive;

	// Notify Blueprint subclasses
	OnStateChanged(bIsActive);
}
