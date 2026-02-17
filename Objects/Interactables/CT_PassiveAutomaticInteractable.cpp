#include "CT_PassiveAutomaticInteractable.h"

ACT_PassiveAutomaticInteractable::ACT_PassiveAutomaticInteractable()
{
	// Passive interactables usually don’t move or toggle
}

void ACT_PassiveAutomaticInteractable::Interact(AActor* InteractingActor)
{
	// Trigger base logic (Blueprint event, UI, etc.)
	Super::Interact(InteractingActor);

	// Custom blueprint event for child handling
	OnConsumed(InteractingActor);

	// Remove the item from the world
	Destroy();
}

void ACT_PassiveAutomaticInteractable::HandleOverlapBegin(
	UPrimitiveComponent* OverlappedComp,
	AActor* OtherActor,
	UPrimitiveComponent* OtherComp,
	int32 OtherBodyIndex,
	bool bFromSweep,
	const FHitResult& SweepResult)
{
	if (OtherActor && OtherActor != this)
	{
		// Expose to Blueprint
		OnEnterInteractionRange(OtherActor);
		Interact(OtherActor);
	}
}

void ACT_PassiveAutomaticInteractable::HandleOverlapEnd(
	UPrimitiveComponent* OverlappedComp,
	AActor* OtherActor,
	UPrimitiveComponent* OtherComp,
	int32 OtherBodyIndex)
{
	if (OtherActor && OtherActor != this)
	{
		// Expose to Blueprint
		OnExitInteractionRange(OtherActor);
	}
}
