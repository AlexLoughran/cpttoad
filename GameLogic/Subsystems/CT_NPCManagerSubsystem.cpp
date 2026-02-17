// Fill out your copyright notice in the Description page of Project Settings.


#include "CT_NPCManagerSubsystem.h"

#include "CaptainToad/Data/CT_DataTypes.h"
#include "CaptainToad/NPC/CT_CharacterNPC.h"
#include "CaptainToad/NPC/CT_NPCController.h"
#include "CaptainToad/NPC/Perception/CT_NPCPerceptionComponent.h"
#include "Perception/AISense_Damage.h"
#include "Perception/AISense_Hearing.h"
#include "Perception/AISense_Sight.h"
#include "Perception/AISense_Touch.h"

void UCT_NPCManagerSubsystem::OnWorldBeginPlay(UWorld& InWorld)
{
	Super::OnWorldBeginPlay(InWorld);
}

FCTStimulusUpdateResult UCT_NPCManagerSubsystem::HandleNPCUpdateStimulusTargets(UCT_NPCPerceptionComponent* PerceptionComponent, FCTPerceptionStimulus& CandidatePerceptionStimulus)
{
	// The goal here is to create a central location for defining Stimuli Priorities so that we can data drive that process WITHOUT having to copy
	// the required data onto every single NPC and enable them to make the decision individually.
	//
	// Potential Risk: this assumes all or nearly all NPCs have the same priorities when responding to incoming Stimuli. Which is true... for now
	

	//bool bUpdateNPCBehavior = false;
	FCTStimulusUpdateResult StimulusUpdateResult;

	if (PerceptionComponent->TargetPerceptionStimulus.SourceActor == nullptr)
	{
		GEngine->AddOnScreenDebugMessage(INDEX_NONE, 60.0f, FColor::Green, TEXT("NPC Manager Subsystem wants to change the Primary Stimulus"));

		StimulusUpdateResult.NewTargetStimulus = CandidatePerceptionStimulus;
		StimulusUpdateResult.bShouldUpdateTargetStimulus = true;
		StimulusUpdateResult.bShouldUpdateTargetActor = true;
		StimulusUpdateResult.NewBehaviorState = CalculateBehaviorState(StimulusUpdateResult.NewTargetStimulus);

		return StimulusUpdateResult;
	}

	int PrimaryStimulusPriority = CalculateStimulusPriorityValue(PerceptionComponent->TargetPerceptionStimulus);
	int CandidateStimulusPriority = CalculateStimulusPriorityValue(CandidatePerceptionStimulus);

	// Same Target Actors
	if (PerceptionComponent->TargetPerceptionStimulus.SourceActor == CandidatePerceptionStimulus.SourceActor)
	{
		if (CandidateStimulusPriority >= PrimaryStimulusPriority || CandidateStimulusPriority == PrimaryStimulusPriority)
		{
			StimulusUpdateResult.NewTargetStimulus = CandidatePerceptionStimulus;
			StimulusUpdateResult.bShouldUpdateTargetStimulus = true;
			StimulusUpdateResult.bShouldUpdateTargetActor = false;
			StimulusUpdateResult.NewBehaviorState = CalculateBehaviorState(StimulusUpdateResult.NewTargetStimulus);

			return StimulusUpdateResult;
		}
		
		StimulusUpdateResult.NewTargetStimulus = PerceptionComponent->TargetPerceptionStimulus;
		StimulusUpdateResult.bShouldUpdateTargetStimulus = false;
		StimulusUpdateResult.bShouldUpdateTargetActor = false;
		//StimulusUpdateResult.NewBehaviorState
		TObjectPtr<ACT_CharacterNPC> NPCCharacter = Cast<ACT_CharacterNPC>(PerceptionComponent->GetOwner());
		StimulusUpdateResult.NewBehaviorState = NPCCharacter->GetNPCController()->GetNPCBehaviorState();

		return StimulusUpdateResult;
	}

	if (CandidateStimulusPriority >= PrimaryStimulusPriority)
	{
		StimulusUpdateResult.NewTargetStimulus = CandidatePerceptionStimulus;
		StimulusUpdateResult.bShouldUpdateTargetStimulus = true;
		StimulusUpdateResult.bShouldUpdateTargetActor = true;
		StimulusUpdateResult.NewBehaviorState = CalculateBehaviorState(StimulusUpdateResult.NewTargetStimulus);

		return StimulusUpdateResult;
	}

	if (CandidateStimulusPriority == PrimaryStimulusPriority)
	{
		if (TargetStimulusIsCloserThanCandidateStimulus(PerceptionComponent->GetOwner(),PerceptionComponent->TargetPerceptionStimulus,CandidatePerceptionStimulus))
		{
			StimulusUpdateResult.NewTargetStimulus = PerceptionComponent->TargetPerceptionStimulus;
			StimulusUpdateResult.bShouldUpdateTargetStimulus = false;
			StimulusUpdateResult.bShouldUpdateTargetActor = false;
			//StimulusUpdateResult.NewBehaviorState
			TObjectPtr<ACT_CharacterNPC> NPCCharacter = Cast<ACT_CharacterNPC>(PerceptionComponent->GetOwner());
			StimulusUpdateResult.NewBehaviorState = NPCCharacter->GetNPCController()->GetNPCBehaviorState();

			return StimulusUpdateResult;
		}
	}

	StimulusUpdateResult.NewTargetStimulus = PerceptionComponent->TargetPerceptionStimulus;
	StimulusUpdateResult.bShouldUpdateTargetStimulus = false;
	StimulusUpdateResult.bShouldUpdateTargetActor = false;
	//StimulusUpdateResult.NewBehaviorState
	TObjectPtr<ACT_CharacterNPC> NPCCharacter = Cast<ACT_CharacterNPC>(PerceptionComponent->GetOwner());
	StimulusUpdateResult.NewBehaviorState = NPCCharacter->GetNPCController()->GetNPCBehaviorState();

	return StimulusUpdateResult;
}



int UCT_NPCManagerSubsystem::CalculateStimulusPriorityValue(const FCTPerceptionStimulus& PerceptionStimulus)
{
	// This is the function that should grow into a data driven priority judge for all incoming Stims
	// @CT TODO:
	// Create a data asset to replace the logic below and pull that data into this Subsystem
	// in order to make the priority logic data driven
	
	FAISenseID SenseID = PerceptionStimulus.Stimulus.Type;
	
	if (SenseID == UAISense::GetSenseID<UAISense_Damage>())
	{
		return 4;
	}
	else if (SenseID == UAISense::GetSenseID<UAISense_Touch>())
	{
		return 3;
	}
	else if (SenseID == UAISense::GetSenseID<UAISense_Sight>())
	{
		return 2;
	}
	else if (SenseID == UAISense::GetSenseID<UAISense_Hearing>())
	{
		return 1;
	}
	else
	{
		return 0;
	}
}

ECT_NPCBehaviorState UCT_NPCManagerSubsystem::CalculateBehaviorState(const FCTPerceptionStimulus& PerceptionStimulus)
{
	FAISenseID SenseID = PerceptionStimulus.Stimulus.Type;
	
	if (SenseID == UAISense::GetSenseID<UAISense_Damage>())
	{
		return ECT_NPCBehaviorState::Afraid;
	}
	else if (SenseID == UAISense::GetSenseID<UAISense_Touch>())
	{
		return ECT_NPCBehaviorState::Afraid;
	}
	else if (SenseID == UAISense::GetSenseID<UAISense_Sight>())
	{
		return ECT_NPCBehaviorState::Afraid;
	}
	else if (SenseID == UAISense::GetSenseID<UAISense_Hearing>())
	{
		return ECT_NPCBehaviorState::Suspicious;
	}
	else
	{
		return ECT_NPCBehaviorState::Neutral;
	}
}

bool UCT_NPCManagerSubsystem::TargetStimulusIsCloserThanCandidateStimulus(const AActor* NPC, const FCTPerceptionStimulus& PrimaryTargetStimulus, const FCTPerceptionStimulus& CandidateTargetStimulus)
{
	float DistanceToPrimaryTargetStimulus = 0.0f;
	float DistanceToCandidateTargetStimulus = 0.0f;
	const float STIMULUS_DISTANCE_COMPARISON_BUFFER = 0.05f;

	if (IsValid(NPC))
	{
		return false;
	}
	
	FVector NPCLocation = NPC->GetActorLocation();
	DistanceToPrimaryTargetStimulus = FVector::DistSquared(PrimaryTargetStimulus.Stimulus.StimulusLocation, NPCLocation);
	DistanceToCandidateTargetStimulus = FVector::DistSquared(CandidateTargetStimulus.Stimulus.StimulusLocation, NPCLocation);

	if (DistanceToCandidateTargetStimulus < (DistanceToPrimaryTargetStimulus - (DistanceToPrimaryTargetStimulus * STIMULUS_DISTANCE_COMPARISON_BUFFER)))
	{
		// Candidate Stimulus is closer
		return false;
	}
	else
	{
		return true;
	}
}

