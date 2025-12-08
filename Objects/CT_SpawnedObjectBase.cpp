// Fill out your copyright notice in the Description page of Project Settings.


#include "CT_SpawnedObjectBase.h"

#include "CT_SpawnedObjectAnchorComponent.h"

ACT_SpawnedObjectBase::ACT_SpawnedObjectBase()
{
	PrimaryActorTick.bCanEverTick = true;
	RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("RootComponent"));
	AnchorComponent = CreateDefaultSubobject<UCT_SpawnedObjectAnchorComponent>(TEXT("Anchor Component"));
	AnchorComponent->SetupAttachment(RootComponent);
	
}





