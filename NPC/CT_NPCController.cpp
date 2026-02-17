// Fill out your copyright notice in the Description page of Project Settings.

#include "CT_NPCController.h"

#include "CaptainToad\NPC\Perception\CT_NPCPerceptionComponent.h"
#include "CaptainToad/Player/CT_PlayerController.h"

class ACT_CharacterPlayer;

ACT_NPCController::ACT_NPCController(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	PerceptionComponent = CreateDefaultSubobject<UCT_NPCPerceptionComponent>(TEXT("PerceptionComponent"));
	SetPerceptionComponent(*PerceptionComponent);
}

void ACT_NPCController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);
	SetGenericTeamId(0);
}

void ACT_NPCController::UpdateControlRotation(float DeltaTime, bool bUpdatePawn)
{
	if (APawn* TempPawn = GetPawn())
	{
		FRotator NewControlRotation = GetControlRotation();

		const FVector FocalPoint = GetFocalPoint();
		if (FAISystem::IsValidLocation(FocalPoint))
		{
			NewControlRotation = (FocalPoint - TempPawn->GetPawnViewLocation()).Rotation();
		}
		else if (bSetControlRotationFromPawnOrientation)
		{
			NewControlRotation = TempPawn->GetActorRotation();
		}
		
		SetControlRotation(NewControlRotation);

		if (bUpdatePawn)
		{
			const FRotator CurrentPawnRotation = TempPawn->GetActorRotation();

			if (CurrentPawnRotation.Equals(NewControlRotation, 0.01) == false)
			{
				TempPawn->FaceRotation(NewControlRotation, DeltaTime);
			}
		}
	}
}

void ACT_NPCController::SetGenericTeamId(const FGenericTeamId& InTeamID)
{
	Super::SetGenericTeamId(InTeamID);
}

FGenericTeamId ACT_NPCController::GetGenericTeamId() const
{
	return TeamId;
}

ETeamAttitude::Type ACT_NPCController::GetTeamAttitudeTowards(const AActor& Other) const
{
	// No Super:: call is on purpose
	FGenericTeamId OtherId = FGenericTeamId::NoTeam;
	
	const IGenericTeamAgentInterface* OtherTeamAgent = Cast<const IGenericTeamAgentInterface>(&Other);

	if (OtherTeamAgent == nullptr)
	{
		if (const APawn* OtherPawn = Cast<APawn>(&Other))
		{
			OtherTeamAgent = Cast<const IGenericTeamAgentInterface>(OtherPawn->GetController());

			if (OtherTeamAgent)
			{
				OtherId = OtherTeamAgent->GetGenericTeamId();
			}
		}
	}
	else
	{
		OtherId = OtherTeamAgent->GetGenericTeamId();
	}

	if (OtherId == 0)
	{
		return ETeamAttitude::Friendly;
	}
	else if (OtherId == 5)
	{
		return ETeamAttitude::Neutral;
	}
	else if (OtherId == 10)
	{
		return ETeamAttitude::Hostile;
	}
	else
	{
		return ETeamAttitude::Friendly;
	}
}

void ACT_NPCController::SetNPCBehaviorState(ECT_NPCBehaviorState NewBehaviorState)
{
	if (NewBehaviorState != ECT_NPCBehaviorState::ECT_Max)
	{
		BehaviorState = NewBehaviorState;
	}
}

ECT_NPCBehaviorState ACT_NPCController::GetNPCBehaviorState()
{
	return BehaviorState;
}

void ACT_NPCController::SetTargetPerceptionStimulus(FCTPerceptionStimulus& NewPerceptionStimulus)
{
	if (NewPerceptionStimulus.SourceActor != nullptr)
	{
		TargetPerceptionStimulus = NewPerceptionStimulus;
	}
}

FCTPerceptionStimulus ACT_NPCController::GetTargetPerceptionStimulus()
{
	return TargetPerceptionStimulus;
}

