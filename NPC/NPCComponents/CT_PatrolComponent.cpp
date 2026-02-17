// Fill out your copyright notice in the Description page of Project Settings.


#include "CT_PatrolComponent.h"

#include "CaptainToad/NPC/CT_CharacterNPC.h"
#include "CaptainToad/Objects/Patrols/CT_PatrolRoute.h"
#include "EnvironmentQuery/EnvQueryManager.h"

UCT_PatrolComponent::UCT_PatrolComponent(const class FObjectInitializer& ObjectInitializer)
{
	/*
	 Weird case here:
	 Without the empty constructor the State Tree Schema that includes Patrol Comp as Context Data will
	 not be able to recognize the Blueprint version of the Comp (AC_PatrolComponent) as the same class.
	 Without that connection, the Context version of the Patrol Component would need to be cast to the BP version
	 in order to use any functionality added to the BP.

	 I'm guessing this has to do with FObjectInitializer 
	 */
}

void UCT_PatrolComponent::BeginPlay()
{
	Super::BeginPlay();

	if (ACT_CharacterNPC* Owner = Cast<ACT_CharacterNPC>(GetOwner()))
	{
		Owner->OnNPCSetupComplete.AddDynamic(this, &UCT_PatrolComponent::AfterPossession);
	}
}

void UCT_PatrolComponent::AfterPossession_Implementation()
{
	if (!IsValid(GetOwner()))
	{
		return;
	}

	if (bNPCShouldPatrol)
	{
		NewPatrolRouteSearch();

		FString TestMsg = FString::Printf(TEXT("%s is a thing and stuff happened"),*GetName());
		GEngine->AddOnScreenDebugMessage(INDEX_NONE, 60.0f, FColor::Red, TestMsg);
	}
}

void UCT_PatrolComponent::UpdatePatrolRouteStatus()
{
	bPatrolExistsWithinRange = false;
	bSearchIsComplete = false;
	
	if (IsValid(CurrentPatrolRoute) && bNPCShouldPatrol)
	{
		bPatrolExistsWithinRange = true;
		bSearchIsComplete = true;
		return;
	}

	if (ShouldReturnToPreviousPatrolRoute())
	{
		bPatrolExistsWithinRange = true;
		bSearchIsComplete = true;
		return;
	}

	// The New Patrol Search requires an EQS Query
	// EQS Results are driven with delegates so we can't call the OnPatrol.. delegate from here - check SearchResults
	NewPatrolRouteSearch();
}

bool UCT_PatrolComponent::ShouldReturnToPreviousPatrolRoute()
{
	if (!IsValid(PreviousPatrolRoute) || (!GetOwner()))
	{
		return false;
	}

	float DistanceToPreviousPatrolRoute = FVector::Distance(PreviousPatrolRoute->GetActorLocation(), GetOwner()->GetActorLocation());

	if (DistanceToPreviousPatrolRoute > ReturnToPatrolSearchRadius)
	{
		return false;
	}

	CurrentPatrolRoute = PreviousPatrolRoute;
	CurrentPatrolRoute->NPCEnteringPatrol();
	
	CurrentPatrolRoute->GetClosestPatrolNodeIndex(GetOwner()->GetActorLocation());
	PreviousNodeIndex = -1;
	
	return true;
}

void UCT_PatrolComponent::NewPatrolRouteSearch()
{
	if(GetOwner())
	{
		PatrolRouteRequest = FEnvQueryRequest(GetNearestPatrolQuery, GetOwner());
		PatrolRouteRequest = PatrolRouteRequest.SetFloatParam(FName("SearchRadius"), NewPatrolSearchRadius);
		PatrolRouteRequest.Execute(EEnvQueryRunMode::SingleResult, this, &UCT_PatrolComponent::SearchResults);
	}
}

void UCT_PatrolComponent::SearchResults(TSharedPtr<FEnvQueryResult> EQSResult)
{
	if (EQSResult->IsSuccessful())
	{
		TObjectPtr<ACT_PatrolRoute> FoundPatrolRoute = Cast<ACT_PatrolRoute>(EQSResult->GetItemAsActor(0));

		if (IsValid(FoundPatrolRoute))
		{
			CurrentPatrolRoute = FoundPatrolRoute;
			CurrentPatrolRoute->NPCEnteringPatrol();
			CurrentNodeIndex = FoundPatrolRoute->GetClosestPatrolNodeIndex(GetOwner()->GetActorLocation());
			PreviousNodeIndex = -1;
			
			bPatrolExistsWithinRange = true;
			bSearchIsComplete = true;
		}
	}
	else
	{
		bPatrolExistsWithinRange = false;
		bSearchIsComplete = true;
	}
}

bool UCT_PatrolComponent::GetNPCTaskDefinition(int NodeIndex, FCTPatrolNodeNPCTaskDefinition& NPCTaskDefinition)
{
	if (!IsValid(CurrentPatrolRoute) || NodeIndex == -1)
	{
		return false;
	}
	
	NPCTaskDefinition = CurrentPatrolRoute->PatrolRouteInformation[NodeIndex];
	return true;
}

int UCT_PatrolComponent::CalculateNextNodeIndex()
{
	switch (CurrentPatrolRoute->PatrolRouteBehavior)
	{
		case ECT_PatrolRouteBehavior::Loop:
			if (CurrentNodeIndex == CurrentPatrolRoute->PatrolRouteInformation.Num() - 1)
			{
				CurrentNodeIndex = 0;
				PreviousNodeIndex = CurrentPatrolRoute->PatrolRouteInformation.Num() - 1;
			}
			else
			{
				PreviousNodeIndex = CurrentNodeIndex;
				CurrentNodeIndex++;
			}
			break;
		
		case ECT_PatrolRouteBehavior::OutAndBack:

			if (CurrentNodeIndex == CurrentPatrolRoute->PatrolRouteInformation.Num() - 1)
			{
				CurrentNodeIndex--;
				PreviousNodeIndex = CurrentPatrolRoute->PatrolRouteInformation.Num() - 1;
			}
			else if (CurrentNodeIndex == 0)
			{
				PreviousNodeIndex = 0;
				CurrentNodeIndex++;
			}
			else if (PreviousNodeIndex > CurrentNodeIndex)
			{
				PreviousNodeIndex = CurrentNodeIndex;
				CurrentNodeIndex--;
			}
			else
			{
				PreviousNodeIndex = CurrentNodeIndex;
				CurrentNodeIndex++;
			}
		
			break;
		
		case ECT_PatrolRouteBehavior::Random:

			if (CurrentNodeIndex == CurrentPatrolRoute->PatrolRouteInformation.Num() - 1)
			{
				PreviousNodeIndex = CurrentNodeIndex;
				CurrentNodeIndex = FMath::RandRange(0, CurrentPatrolRoute->PatrolRouteInformation.Num() - 1);

				if (CurrentNodeIndex == PreviousNodeIndex)
				{
					CurrentNodeIndex--;
				}
			}
			else
			{
				PreviousNodeIndex = CurrentNodeIndex;
				CurrentNodeIndex = FMath::RandRange(0, CurrentPatrolRoute->PatrolRouteInformation.Num() - 1);

				if (CurrentNodeIndex == PreviousNodeIndex)
				{
					CurrentNodeIndex++;
				}
			}
			
				break;

		case ECT_PatrolRouteBehavior::HUB_Random:
			if (CurrentNodeIndex == 0)
			{
				CurrentNodeIndex = FMath::RandRange(1, CurrentPatrolRoute->PatrolRouteInformation.Num() - 1);

				if (CurrentNodeIndex == PreviousNodeIndex)
				{
					if (PreviousNodeIndex == CurrentPatrolRoute->PatrolRouteInformation.Num() - 1)
					{
						CurrentNodeIndex--;
					}
					else
					{
						CurrentNodeIndex++;
					}
				}
				PreviousNodeIndex = 0;
			}
			else
			{
				PreviousNodeIndex = CurrentNodeIndex;
				CurrentNodeIndex = 0;
			}
		
		break;

		case ECT_PatrolRouteBehavior::HUB_InOrder:

			if (CurrentNodeIndex == 0)
			{
				if (PreviousNodeIndex == -1 || PreviousNodeIndex == CurrentPatrolRoute->PatrolRouteInformation.Num() - 1)
				{
					CurrentNodeIndex = 1;
					PreviousNodeIndex = 0;
				}
				else 
				{
					CurrentNodeIndex = PreviousNodeIndex + 1;
				}
				
			}
			else
			{
				PreviousNodeIndex = CurrentNodeIndex;
				CurrentNodeIndex = 0;
			}
			break;
		
		case ECT_PatrolRouteBehavior::ECT_Max:
			break;
	}
	
	return CurrentNodeIndex;
}

void UCT_PatrolComponent::ExitPatrolRoute()
{
	if (!IsValid(CurrentPatrolRoute))
	{
		CurrentPatrolRoute = nullptr;
		PreviousPatrolRoute = nullptr;
		return;
	}
	CurrentPatrolRoute->NPCExitingPatrol();
	PreviousPatrolRoute = CurrentPatrolRoute;
	CurrentPatrolRoute = nullptr;
}


