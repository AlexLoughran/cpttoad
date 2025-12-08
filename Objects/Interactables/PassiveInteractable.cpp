#include "PassiveInteractable.h"

APassiveInteractable::APassiveInteractable()
{
	// Passive interactables usually don’t move or toggle
}

void APassiveInteractable::Interact(AActor* InteractingActor)
{
	// Trigger base logic (Blueprint event, UI, etc.)
	Super::Interact(InteractingActor);

	// Custom blueprint event for child handling
	OnConsumed(InteractingActor);

}

