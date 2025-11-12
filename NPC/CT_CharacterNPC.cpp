// Fill out your copyright notice in the Description page of Project Settings.


#include "CT_CharacterNPC.h"


#include "CaptainToad/Abilities/CT_AbilitySystemComponent.h"
#include "CaptainToad/Abilities/CT_AbilitySystemHelperComponent.h"
#include "CT_NPCController.h"

ACT_CharacterNPC::ACT_CharacterNPC(const FObjectInitializer& ObjectInitializer)
{
	AbilitySystemComponent = CreateDefaultSubobject<UCT_AbilitySystemComponent>("AbilitySystemComponent");
	AbilitySystemHelper = CreateDefaultSubobject<UCT_AbilitySystemHelperComponent>(FName("AbilitySystemHelperComponent"));
}

void ACT_CharacterNPC::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);

	if (!InitiateAbilitySystemComponent())
	{
		return;
	}
}

UCT_AbilitySystemComponent* ACT_CharacterNPC::GetCTAbilitySystemComponent() const
{
	if (IsValid(AbilitySystemComponent))
	{
		return AbilitySystemComponent;
	}
	return nullptr;
}

bool ACT_CharacterNPC::InitiateAbilitySystemComponent()
{
	if (IsValid(AbilitySystemComponent))
	{
		AbilitySystemComponent->InitAbilityActorInfo(this, this);
		return true;
	}
	return false;
}

ACT_NPCController* ACT_CharacterNPC::GetNPCController()
{
	if (ACT_NPCController* NPCController = Cast<ACT_NPCController>(GetController()))
	{
		return NPCController;
	}
	return nullptr;
}
