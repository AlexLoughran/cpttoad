// Fill out your copyright notice in the Description page of Project Settings.


#include "CT_Statics.h"

#include "CaptainToad/Objects/CT_CameraMovementVolume.h"
#include "CaptainToad/Player/CT_CharacterPlayer.h"
#include "Components/BoxComponent.h"


UCT_Statics::UCT_Statics(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
}

ACT_PlayerController* UCT_Statics::GetACTPlayerController(UObject* Object)
{
	if (auto PlayerCharacter = Cast<ACT_CharacterPlayer>(Object))
	{
		return PlayerCharacter->GetCTPlayerController();
	}

	return nullptr;
}


FVector UCT_Statics::MapWorldLocationBetweenVolumes(const FVector& ActorLocation,
	ACT_VolumeBase* ActorVolume, ACT_VolumeBase* SecondVolume)
{
	if (SecondVolume && ActorVolume)
	{
		FTransform ActorVolumeComponentTransform = ActorVolume->BoxComponent->GetComponentTransform();
		FVector ActorRelativePosition = ActorVolumeComponentTransform.InverseTransformPosition(ActorLocation);
		FVector NormalizedVector = FVector( ActorRelativePosition.X / ActorVolume->BoxComponent->GetUnscaledBoxExtent().X,  ActorRelativePosition.Y / ActorVolume->BoxComponent->GetUnscaledBoxExtent().Y,  ActorRelativePosition.Z / ActorVolume->BoxComponent->GetUnscaledBoxExtent().Z);
		
		
		FVector SecondVolumeVector = FVector(
			(SecondVolume->BoxComponent->GetUnscaledBoxExtent().X * NormalizedVector.X) + SecondVolume->BoxComponent->GetComponentTransform().GetLocation().X,
			(SecondVolume->BoxComponent->GetUnscaledBoxExtent().Y * NormalizedVector.Y) + SecondVolume->BoxComponent->GetComponentTransform().GetLocation().Y,
			(SecondVolume->BoxComponent->GetUnscaledBoxExtent().Z * NormalizedVector.Z) + SecondVolume->BoxComponent->GetComponentTransform().GetLocation().Z
			);

		return SecondVolumeVector;
	}
	return FVector::ZeroVector;
}

float UCT_Statics::CalculateVolumeBottomEdge(ACT_VolumeBase* Volume, float BufferPercentage)
{
	if (Volume == nullptr)
	{
		return 0.0f;
	}

	if (BufferPercentage > 1.0f)
	{
		BufferPercentage = BufferPercentage / 100.0f;
	}

	return (Volume->GetActorLocation().Z - Volume->BoxComponent->GetUnscaledBoxExtent().Z) + (Volume->BoxComponent->GetUnscaledBoxExtent().Z * BufferPercentage);
}
