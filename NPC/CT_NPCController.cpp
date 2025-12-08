// Fill out your copyright notice in the Description page of Project Settings.


#include "CT_NPCController.h"

#include "CaptainToad\NPC\Perception\CT_NPCPerceptionComponent.h"

ACT_NPCController::ACT_NPCController(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	PerceptionComponent = CreateDefaultSubobject<UCT_NPCPerceptionComponent>(TEXT("PerceptionComponent"));
}

void ACT_NPCController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);
	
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