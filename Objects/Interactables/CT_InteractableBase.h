#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "GameFramework/Actor.h"
#include "CT_InteractableBase.generated.h"

class USphereComponent;
// class UShapeComponent;
UCLASS()
class CAPTAINTOAD_API ACT_InteractableBase : public AActor
{
	GENERATED_BODY()

public:
	ACT_InteractableBase();
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	FGameplayTag InteractingActorTagNeeded = FGameplayTag::RequestGameplayTag("Player.Type");

protected:

	//OnConstruction all shapes such as box colliders will have their generate overlap events set to true if this boolean is enabled.
	UPROPERTY(BlueprintReadWrite,EditAnywhere,Category="Interactable")
	bool bEnableAllShapesToOverlap = false;

	//OnConstruction all meshes will have their generate overlap events set to false if this boolean is enabled.
	UPROPERTY(BlueprintReadWrite,EditAnywhere,Category="Interactable")
	bool bDisableAllMeshToOverlap = false;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	USceneComponent* Root;
	
	virtual void BeginPlay() override;
	virtual void OnConstruction(const FTransform& Transform) override;

	// C++ overlap handlers
	UFUNCTION()
	virtual void HandleOverlapBegin(
		UPrimitiveComponent* OverlappedComp,
		AActor* OtherActor,
		UPrimitiveComponent* OtherComp,
		int32 OtherBodyIndex,
		bool bFromSweep,
		const FHitResult& SweepResult);

	UFUNCTION()
	virtual void HandleOverlapEnd(
		UPrimitiveComponent* OverlappedComp,
		AActor* OtherActor,
		UPrimitiveComponent* OtherComp,
		int32 OtherBodyIndex);


public:

	// Called manually by player or overlap logic
	UFUNCTION(BlueprintCallable, Category="Interactable")
	virtual void Interact(AActor* InteractingActor);

	// Blueprint events
	UFUNCTION(BlueprintImplementableEvent, Category="Interactable")
	void OnInteract(AActor* InteractingActor);

	UFUNCTION(BlueprintImplementableEvent, Category="Interactable")
	void OnEnterInteractionRange(AActor* OtherActor);

	UFUNCTION(BlueprintImplementableEvent, Category="Interactable")
	void OnExitInteractionRange(AActor* OtherActor);
};
