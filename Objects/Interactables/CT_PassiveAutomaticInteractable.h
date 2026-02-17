#pragma once

#include "CoreMinimal.h"
#include "CT_InteractableBase.h"
#include "CT_PassiveAutomaticInteractable.generated.h"

UCLASS()
class CAPTAINTOAD_API ACT_PassiveAutomaticInteractable : public ACT_InteractableBase
{
	GENERATED_BODY()

public:
	ACT_PassiveAutomaticInteractable();

	// Passive items usually disappear once interacted with
	virtual void Interact(AActor* InteractingActor) override;

protected:
	
	
	// Optional: Blueprint event before destruction
	UFUNCTION(BlueprintImplementableEvent, Category="Interactable")
	void OnConsumed(AActor* InteractingActor);

	// C++ overlap handlers
	
	virtual void HandleOverlapBegin(
		UPrimitiveComponent* OverlappedComp,
		AActor* OtherActor,
		UPrimitiveComponent* OtherComp,
		int32 OtherBodyIndex,
		bool bFromSweep,
		const FHitResult& SweepResult) override;

	
	virtual void HandleOverlapEnd(
		UPrimitiveComponent* OverlappedComp,
		AActor* OtherActor,
		UPrimitiveComponent* OtherComp,
		int32 OtherBodyIndex) override;
};
