// Fill out your copyright notice in the Description page of Project Settings.


#include "CT_CharacterNPC.h"


#include "CaptainToad/Abilities/CT_AbilitySystemComponent.h"
#include "CaptainToad/Abilities/CT_AbilitySystemHelperComponent.h"
#include "CaptainToad/Character/CT_CharacterMovementComponent.h"
#include "Components/CapsuleComponent.h"
#include "CT_NPCController.h"
#include "StateTree/CT_NPCStateTreeComponent.h"

ACT_CharacterNPC::ACT_CharacterNPC(const FObjectInitializer& ObjectInitializer):
	Super(ObjectInitializer.SetDefaultSubobjectClass<UCT_CharacterMovementComponent>(ACharacter::CharacterMovementComponentName))
{
	AbilitySystemComponent = CreateDefaultSubobject<UCT_AbilitySystemComponent>(TEXT("AbilitySystemComponent"));
	AbilitySystemHelper = CreateDefaultSubobject<UCT_AbilitySystemHelperComponent>(TEXT("AbilitySystemHelperComponent"));
	StateTreeComponent = CreateDefaultSubobject<UCT_NPCStateTreeComponent>(TEXT("StateTreeComponent"));

	GetCapsuleComponent()->InitCapsuleSize(13.0f, 35.0f);

	GetMesh()->SetRelativeLocation(FVector(0.f, 0.f, -92.f));
	GetMesh()->SetRelativeRotation(FRotator(0.f, -90.f, 0.f));
}

void ACT_CharacterNPC::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);
	
	ensure(InitiateAbilitySystemComponent());

	if (ACT_NPCController* NPCController = GetNPCController())
	{
		// Trigger getting the perception data from the attribute set
	}

	if (IsValid(StateTreeComponent))
	{
		StateTreeComponent->StartLogic();
	}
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

UCT_AbilitySystemComponent* ACT_CharacterNPC::GetCTAbilitySystemComponent() const
{
	if (IsValid(AbilitySystemComponent))
	{
		return AbilitySystemComponent;
	}
	return nullptr;
}



ACT_NPCController* ACT_CharacterNPC::GetNPCController()
{
	if (ACT_NPCController* NPCController = Cast<ACT_NPCController>(GetController()))
	{
		return NPCController;
	}
	return nullptr;
}

TObjectPtr<UCT_NPCStateTreeComponent> ACT_CharacterNPC::GetNPCStateTreeComponent()
{
	if (IsValid(StateTreeComponent))
	{
		return StateTreeComponent;
	}
	return nullptr;
}