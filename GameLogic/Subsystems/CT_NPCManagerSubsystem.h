// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CaptainToad/Data/CT_DataTypes.h"
#include "Subsystems/WorldSubsystem.h"
#include "Perception/AIPerceptionComponent.h"

#include "CT_NPCManagerSubsystem.generated.h"

class UCT_NPCPerceptionComponent;

UCLASS()
class CAPTAINTOAD_API UCT_NPCManagerSubsystem : public UWorldSubsystem
{
	GENERATED_BODY()

public:
	virtual void OnWorldBeginPlay(UWorld& InWorld) override;
	FCTStimulusUpdateResult HandleNPCUpdateStimulusTargets(UCT_NPCPerceptionComponent* PerceptionComponent, FCTPerceptionStimulus& CandidatePerceptionStimulus);
	int CalculateStimulusPriorityValue(const FCTPerceptionStimulus& PerceptionStimulus);
	ECT_NPCBehaviorState CalculateBehaviorState(const FCTPerceptionStimulus& PerceptionStimulus);
	bool TargetStimulusIsCloserThanCandidateStimulus(const AActor* NPC, const FCTPerceptionStimulus& PrimaryTargetStimulus, const FCTPerceptionStimulus& CandidateTargetStimulus);
};
