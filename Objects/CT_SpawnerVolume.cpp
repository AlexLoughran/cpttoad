// Fill out your copyright notice in the Description page of Project Settings.


#include "CT_SpawnerVolume.h"

#include "CaptainToad/GameLogic/Subsystems/CT_SpawningWorldSubsystem.h"
#include "Components/BoxComponent.h"

ACT_SpawnerVolume::ACT_SpawnerVolume(const FObjectInitializer& ObjectInitializer) : Super(ObjectInitializer)
{
	BoxComponent->SetGenerateOverlapEvents(true);
	BoxComponent->SetCollisionProfileName(TEXT("OverlapAllDynamic"));
	BoxComponent->OnComponentBeginOverlap.AddDynamic(this, &ACT_SpawnerVolume::OnOverlapBegin);
}

void ACT_SpawnerVolume::OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (OtherActor->ActorHasTag("Player"))
	{
		if (IsValid(GetWorld()->GetSubsystem<UCT_SpawningWorldSubsystem>()))
		{
			GetWorld()->GetSubsystem<UCT_SpawningWorldSubsystem>()->ActivateSpawnerUsingVolume(this);
		}
	}
}



