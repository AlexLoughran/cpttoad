#include "CT_PassiveInteractable.h"

ACT_PassiveInteractable::ACT_PassiveInteractable()
{
	// Passive interactables usually don’t move or toggle
}

void ACT_PassiveInteractable::Interact(AActor* InteractingActor)
{
	// Trigger base logic (Blueprint event, UI, etc.)
	Super::Interact(InteractingActor);

	// Custom blueprint event for child handling
	OnConsumed(InteractingActor);

}

