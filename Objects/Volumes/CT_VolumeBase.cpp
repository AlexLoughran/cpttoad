// Fill out your copyright notice in the Description page of Project Settings.


#include "CT_VolumeBase.h"

#include "Components/BoxComponent.h"


#if WITH_EDITOR
#include "Selection.h"
#endif


ACT_VolumeBase::ACT_VolumeBase(const FObjectInitializer& ObjectInitializer) : Super(ObjectInitializer)
{
	BoxComponent = CreateDefaultSubobject<UBoxComponent>(TEXT("BoxComponent"));
	SetRootComponent(BoxComponent);
	BoxComponent->SetCollisionResponseToAllChannels(ECollisionResponse::ECR_Ignore);
	BoxComponent->SetCollisionProfileName(CollisionProfile.Name, false);
	BoxComponent->CanCharacterStepUpOn = ECB_No;
	BoxComponent->SetGenerateOverlapEvents(false);
	BoxComponent->SetLineThickness(4.0f);

#if WITH_EDITOR
	PrimaryActorTick.bCanEverTick = true;
	USelection::SelectionChangedEvent.AddUObject(this, &ACT_VolumeBase::OnSelectionChanged);
#endif
}

void ACT_VolumeBase::OnSelectionChanged(UObject* SelectedObject)
{
	if (USelection* SelectionData = Cast<USelection>(SelectedObject))
	{
		TArray<TWeakObjectPtr<UObject>> OutSelectedObjects;
		SelectionData->GetSelectedObjects(OutSelectedObjects);

		if (OutSelectedObjects.Num() > 0)
		{
			for (TWeakObjectPtr<UObject> Object : OutSelectedObjects)
			{
				if (Object == this)
				{
					bIAmSelected = true;
					return;
				}
			}
		}
	}
	if (bIAmSelected)
	{
		ConvertScaleIntoBoxExtent();
		bIAmSelected = false;
	}
}

void ACT_VolumeBase::ConvertScaleIntoBoxExtent()
{
	if (this->GetActorScale().X != 1.0f || this->GetActorScale().Y != 1.0f || this->GetActorScale().Z != 1.0f)
	{
		FVector TempScale = FVector(GetActorScale().X, GetActorScale().Y, GetActorScale().Z);
		BoxComponent->SetBoxExtent(
			FVector(
				BoxComponent->GetUnscaledBoxExtent().X * TempScale.X,
				BoxComponent->GetUnscaledBoxExtent().Y * TempScale.Y,
				BoxComponent->GetUnscaledBoxExtent().Z * TempScale.Z));
		this->SetActorScale3D(FVector(1.0f, 1.0f, 1.0f));
	}
}


