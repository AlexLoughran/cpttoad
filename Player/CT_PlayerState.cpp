// Fill out your copyright notice in the Description page of Project Settings.


#include "CT_PlayerState.h"

#include "CaptainToad\Abilities\CT_AbilitySystemComponent.h"

ACT_PlayerState::ACT_PlayerState()
{
	AbilitySystemComponent = CreateDefaultSubobject<UCT_AbilitySystemComponent>(TEXT("AbilitySystemComponent"));
	SetNetUpdateFrequency(100.0f);
}

UCT_AbilitySystemComponent* ACT_PlayerState::GetCTAbilitySystemComponent() const
{
	if (IsValid(AbilitySystemComponent))
	{
		return AbilitySystemComponent;
	}
	return nullptr;
}

bool ACT_PlayerState::InitiateAbilitySystemComponent()
{
	// Playing around with Interfaces for this part of the project was probably a mistake
	return true;
}

