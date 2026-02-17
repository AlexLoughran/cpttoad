// Fill out your copyright notice in the Description page of Project Settings.


#include "CT_PatrolEditorSubsystem.h"

#include "CaptainToad/Objects/Patrols/CT_PatrolNode.h"
#include "CaptainToad/Objects/Patrols/CT_PatrolRoute.h"
#include "CT_DebugEditorString.h"
#include "Kismet/GameplayStatics.h"
#include "Selection.h"

void UCT_PatrolEditorSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);
	
	USelection::SelectionChangedEvent.AddUObject(this, &UCT_PatrolEditorSubsystem::OnSelectEvent);
}

void UCT_PatrolEditorSubsystem::OnSelectEvent(UObject* SelectedObject)
{
	if (USelection* SelectionData = Cast<USelection>(SelectedObject))
	{
		TArray<TWeakObjectPtr<UObject>> OutSelectedObjects;
		SelectionData->GetSelectedObjects(OutSelectedObjects);

		bRelevantRouteSelected = false;
		bRelevantNodeSelected = false;
		
		if (OutSelectedObjects.Num() > 0)
		{
			for (TWeakObjectPtr<UObject> Object : OutSelectedObjects)
			{
				if (ACT_PatrolRoute* SelectedRoute = Cast<ACT_PatrolRoute>(Object))
				{
					TargetPatrolRoute = SelectedRoute;
					bShouldTick = true;
					bRelevantRouteSelected = true;
					
					return;
				}

				if ((!bRelevantRouteSelected))
				{
					if (ACT_PatrolNode* SelectedNode = Cast<ACT_PatrolNode>(Object))
					{
						TargetPatrolNode = SelectedNode;
						bShouldTick = true;
						bRelevantNodeSelected = true;
					}	
				}
			}
		}
	}

	if (!bRelevantRouteSelected && !bRelevantNodeSelected)
	{
		// I want to limit how often this is called
		if (TargetPatrolNode != nullptr || TargetPatrolRoute != nullptr)
		{
			UpdateDebugLabelPosition();
		}
		bShouldTick = false;
		TargetPatrolRoute = nullptr;
		TargetPatrolNode = nullptr;
		
	}
}

void UCT_PatrolEditorSubsystem::OnSelectPatrolRoute(ACT_PatrolRoute* Route)
{
	if (Route->PatrolNodesInput.Num() > 1 && Route->PatrolRouteType == ECT_PatrolRouteType::Node)
	{
		DrawPatrolRoutePathAndArrows(Route);
	}

	if (Route->VolumePoints.Num() > 1 && Route->PatrolRouteType == ECT_PatrolRouteType::Volume)
	{
		DrawGeneratedNodeLocationsWhenVolumeBased(Route);
		DrawPatrolRoutePathAndArrows(Route);
	}
}

void UCT_PatrolEditorSubsystem::DrawPatrolRoutePathAndArrows(ACT_PatrolRoute* Route)
{
	int PreviousNodeIndex = -1;
	for (int32 i = 0; i < Route->PatrolRouteInformation.Num(); i++)
	{
		int CurrentNodeIndex = i;
		int LastNodeIndex = Route->PatrolRouteInformation.Num() - 1;
		int NextNodeIndex = CalculateNextRouteNodeIndexForVisuals(CurrentNodeIndex, LastNodeIndex, Route->PatrolRouteBehavior);

		FVector StartLine = Route->PatrolRouteInformation[CurrentNodeIndex].NodeTransform.GetLocation();
		FVector EndLine = Route->PatrolRouteInformation[NextNodeIndex].NodeTransform.GetLocation();
		
		DrawDebugLine(
			GEditor->GetEditorWorldContext().World(),
			StartLine,
			EndLine,
			LineColor,
			false, -1.0f, 100, 3.0f
		);

		FVector Direction = EndLine - StartLine;

		if (!Direction.IsNearlyZero())
		{
			Direction.Normalize();

			float DesiredLength = 60.0f;
			FVector TargetPoint = StartLine + (Direction * DesiredLength);
			
			DrawDebugDirectionalArrow(
				GEditor->GetEditorWorldContext().World(),
				FVector(StartLine.X, StartLine.Y, StartLine.Z + 5.0f),
				FVector(TargetPoint.X, TargetPoint.Y, TargetPoint.Z + 5.0f),
				20.0f,
				FColor::Red,
				false, -1.0f, 3,5.0f
			);
		}
	}
}

void UCT_PatrolEditorSubsystem::DrawGeneratedNodeLocationsWhenVolumeBased(ACT_PatrolRoute* Route)
{
	float BoxSize = 5.0f;
	
	for (int i = 0; i < Route->VolumePoints.Num(); i++)
	{
		DrawDebugBox(
				GEditor->GetEditorWorldContext().World(),
				Route->PatrolRouteInformation[i].NodeTransform.GetLocation(),
				FVector(BoxSize),
				LineColor,
				false, -1.0f, 3,5.0f
			);
	}
}


void UCT_PatrolEditorSubsystem::OnSelectPatrolNode(ACT_PatrolNode* Node)
{
	if (!IsValid(Node))
	{
		return;
	}

	for (int i = 0; i < Node->OwningPatrolRoutes.Num(); i++)
	{
		if (IsValid(Node->OwningPatrolRoutes[i]))
		{
			FVector Location = Node->OwningPatrolRoutes[i]->GetActorLocation();
			
			DrawDebugDirectionalArrow(
				GEditor->GetEditorWorldContext().World(),
				FVector(Location.X, Location.Y, Location.Z + 100.f),
				FVector(Location.X, Location.Y, Location.Z + 40.f),
				50.0f,
				ArrowColor,
				false,
				-1.0f,0,7.0f
			);
		}
	}
	
}


bool UCT_PatrolEditorSubsystem::IsTickable() const
{
	return bShouldTick;
}



void UCT_PatrolEditorSubsystem::Tick(float DeltaTime)
{
	if (bRelevantRouteSelected)
	{
		OnSelectPatrolRoute(TargetPatrolRoute);
	}
	else if (bRelevantNodeSelected)
	{
		OnSelectPatrolNode(TargetPatrolNode);
	}
}

TStatId UCT_PatrolEditorSubsystem::GetStatId() const
{
	//Boilerplate function to link this subsystem into the Unreal Profiler, which is required to enable Ticking
	RETURN_QUICK_DECLARE_CYCLE_STAT(UCT_PatrolEditorSubsystem, STATGROUP_Tickables);
}

int UCT_PatrolEditorSubsystem::CalculateNextRouteNodeIndexForVisuals(int NodeIndex, int LastNodeIndex, ECT_PatrolRouteBehavior PatrolRouteBehavior)
{
	if (PatrolRouteBehavior == ECT_PatrolRouteBehavior::Loop)
	{
		if (NodeIndex == LastNodeIndex)
		{
			return 0;
		}
		return ++NodeIndex;
	}
	
	if (PatrolRouteBehavior == ECT_PatrolRouteBehavior::OutAndBack)
	{
		if (NodeIndex == LastNodeIndex)
		{
			return --NodeIndex;
		}

		return ++NodeIndex;
	}

	if (PatrolRouteBehavior ==  ECT_PatrolRouteBehavior::Random)
	{
		return FMath::RandRange(0, LastNodeIndex);
	}

	return 0;
}

void UCT_PatrolEditorSubsystem::UpdateDebugLabelPosition()
{
	TArray<AActor*> FoundActors;
	UGameplayStatics::GetAllActorsOfClass(GEditor->GetEditorWorldContext().World(), ACT_PatrolNode::StaticClass(), FoundActors);

	for (AActor* Actor : FoundActors)
	{
		if (ACT_PatrolNode* PatrolNode = Cast<ACT_PatrolNode>(Actor))
		{
			PatrolNode->DebugStringComponent->CreateDebugSceneProxy();
		}
	}
}