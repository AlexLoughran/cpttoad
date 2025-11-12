// Fill out your copyright notice in the Description page of Project Settings.


#include "CT_CameraMovementVolume.h"

#include "Components/BoxComponent.h"

ACT_CameraMovementVolume::ACT_CameraMovementVolume()
{
	BoxComponent = CreateDefaultSubobject<UBoxComponent>(TEXT("BoxComponent"));
	SetRootComponent(BoxComponent);
	BoxComponent->SetCollisionResponseToAllChannels(ECollisionResponse::ECR_Ignore);
	BoxComponent->SetCollisionProfileName(CollisionProfile.Name, false);
	BoxComponent->CanCharacterStepUpOn = ECB_No;
	BoxComponent->SetGenerateOverlapEvents(false);
}


