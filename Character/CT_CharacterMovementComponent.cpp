// Fill out your copyright notice in the Description page of Project Settings.


#include "CT_CharacterMovementComponent.h"

#include "CaptainToad/Abilities/CT_AbilitySystemInterface.h"
#include "CaptainToad\Abilities\Attributes\CT_Move_AttributeSet.h"
#include "CaptainToad\Abilities\CT_AbilitySystemComponent.h"

void UCT_CharacterMovementComponent::BeginPlay()
{
	Super::BeginPlay();

	MaxStepHeight = 15.0f;
}

float UCT_CharacterMovementComponent::GetMaxSpeed() const
{
	if (MoveAttributeSet)
	{
		return MoveAttributeSet->GetMoveSpeedMax() * MoveAttributeSet->GetMoveSpeedModifier();
	}
	return Super::GetMaxSpeed();
}

float UCT_CharacterMovementComponent::GetGravityZ() const
{
	if (MoveAttributeSet)
	{
		return Super::GetGravityZ() * MoveAttributeSet->GetGravityModifier();
	}
	return Super::GetGravityZ();
}

void UCT_CharacterMovementComponent::InitializeMovementValuesFromAttributeSet(UCT_AbilitySystemComponent* ASC)
{
	if(IsValid(ASC))
	{
		// Every Character regardless of Ghost or Human SHOULD need a Move Set, so I'm ok with this for now
		MoveAttributeSet = ASC->GetSet<UCT_Move_AttributeSet>();
		ensure(IsValid(MoveAttributeSet));
	}
}
