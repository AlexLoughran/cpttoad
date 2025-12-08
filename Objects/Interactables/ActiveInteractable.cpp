#include "ActiveInteractable.h"

AActiveInteractable::AActiveInteractable()
{
	// Active interactables have state (door open/closed, switch toggled)
}

void AActiveInteractable::Interact(AActor* InteractingActor)
{
	// Trigger base blueprint logic
	Super::Interact(InteractingActor);

	// Toggle the active state
	bIsActive = !bIsActive;

	// Notify Blueprint subclasses
	OnStateChanged(bIsActive);
}
