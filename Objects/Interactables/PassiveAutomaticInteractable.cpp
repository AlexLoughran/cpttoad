#include "PassiveAutomaticInteractable.h"

APassiveAutomaticInteractable::APassiveAutomaticInteractable()
{
	// Passive interactables usually don’t move or toggle
}

void APassiveAutomaticInteractable::Interact(AActor* InteractingActor)
{
	// Trigger base logic (Blueprint event, UI, etc.)
	Super::Interact(InteractingActor);

	// Custom blueprint event for child handling
	OnConsumed(InteractingActor);

	// Remove the item from the world
	Destroy();
}

void APassiveAutomaticInteractable::HandleOverlapBegin(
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

void APassiveAutomaticInteractable::HandleOverlapEnd(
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
