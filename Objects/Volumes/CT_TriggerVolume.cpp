// Fill out your copyright notice in the Description page of Project Settings.


#include "CT_TriggerVolume.h"

#include "Components/BoxComponent.h"

void ACT_TriggerVolume::BeginPlay()
{
	Super::BeginPlay();

	BoxComponent->SetGenerateOverlapEvents(true);
	BoxComponent->SetCollisionProfileName(CollisionProfile.Name, true);
}
