#include "CT_InteractableBase.h"
#include "Components/ShapeComponent.h"
#include "Components/StaticMeshComponent.h"
#include "../../Player/CT_CharacterPlayer.h"

ACT_InteractableBase::ACT_InteractableBase()
{
	Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	RootComponent = Root;

	
}

void ACT_InteractableBase::BeginPlay()
{
	Super::BeginPlay();
}

void ACT_InteractableBase::HandleOverlapBegin(
	UPrimitiveComponent* OverlappedComp,
	AActor* OtherActor,
	UPrimitiveComponent* OtherComp,
	int32 OtherBodyIndex,
	bool bFromSweep,
	const FHitResult& SweepResult)
{
	UE_LOG(LogTemp, Warning, TEXT("Interactable '%s' has HandleOverlapBegin!"),
			   *GetName());
	if (OtherActor && OtherActor != this)
	{
		// Expose to Blueprint
		OnEnterInteractionRange(OtherActor);

		ACT_CharacterPlayer* CharacterPlayer = Cast<ACT_CharacterPlayer>(OtherActor);
		if (CharacterPlayer )
		{
			CharacterPlayer->Interactables.Add(this);
		}
	}
}

void ACT_InteractableBase::HandleOverlapEnd(
	UPrimitiveComponent* OverlappedComp,
	AActor* OtherActor,
	UPrimitiveComponent* OtherComp,
	int32 OtherBodyIndex)
{
	if (OtherActor && OtherActor != this)
	{
		// Expose to Blueprint
		OnExitInteractionRange(OtherActor);

		ACT_CharacterPlayer* CharacterPlayer = Cast<ACT_CharacterPlayer>(OtherActor);
		if (CharacterPlayer )
		{
			CharacterPlayer->Interactables.Remove(this);
		}
	}
}

void ACT_InteractableBase::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);

	// Iterate existing colliders only
	TArray<UShapeComponent*> ShapeComponents;
	GetComponents<UShapeComponent>(ShapeComponents);

	for (UShapeComponent* ShapeComp : ShapeComponents)
	{
		if (!ShapeComp) continue;

		if (bEnableAllShapesToOverlap)
		{
			// Setup overlap events, enable collision, etc.
			ShapeComp->SetGenerateOverlapEvents(true);
		}

		if (!ShapeComp->OnComponentBeginOverlap.IsAlreadyBound(this, &ACT_InteractableBase::HandleOverlapBegin))
		{
			ShapeComp->OnComponentBeginOverlap.AddDynamic(this, &ACT_InteractableBase::HandleOverlapBegin);
		}
		
		if (!ShapeComp->OnComponentEndOverlap.IsAlreadyBound(this, &ACT_InteractableBase::HandleOverlapEnd))
		{
			ShapeComp->OnComponentEndOverlap.AddDynamic(this, &ACT_InteractableBase::HandleOverlapEnd);
		}
	}

	if (bDisableAllMeshToOverlap)
	{
		TArray<UMeshComponent*> Meshes;
		GetComponents<UMeshComponent>(Meshes);

		for (UMeshComponent* Mesh : Meshes)
		{
			if (!Mesh) continue;

			Mesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
			Mesh->SetGenerateOverlapEvents(false);
		}
	}
}

void ACT_InteractableBase::Interact(AActor* InteractingActor)
{
	OnInteract(InteractingActor);
}
