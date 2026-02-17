// Fill out your copyright notice in the Description page of Project Settings.

#include "CT_PatrolRoute.h"

#include "Algo/RandomShuffle.h"
#include "CaptainToad/Misc/CT_Statics.h"
#include "CaptainToad/Objects/Volumes/CT_AreaVolume.h"
#include "Components/BillboardComponent.h"
#include "Components/BoxComponent.h"
#include "CT_PatrolNode.h"
#include "Kismet/KismetMathLibrary.h"
#include "NavigationSystem.h"
#include "Selection.h"

DEFINE_LOG_CATEGORY(LogNPCPatrolRoute);

ACT_PatrolRoute::ACT_PatrolRoute()
{
	EditorIcon = CreateDefaultSubobject<UBillboardComponent>(TEXT("EditorIcon"));
	RootComponent = EditorIcon;

#if WITH_EDITORONLY_DATA

	// Setup Custom Icon
	static ConstructorHelpers::FObjectFinder<UTexture2D> IconTexture(TEXT("/Game/Texture/Icons/PatrolIcons/T_PatrolRouteIcon.T_PatrolRouteIcon"));

	if (IconTexture.Succeeded())
	{
		EditorIcon->Sprite = IconTexture.Object;
		EditorIcon->bIsScreenSizeScaled = true; // Keeps the icon readable at distances
		EditorIcon->SetEditorScale(0.5f);
	}

	//Setup Selection Event
	PrimaryActorTick.bCanEverTick = true;

	USelection::SelectionChangedEvent.AddUObject(this, &ACT_PatrolRoute::OnSelectEvent);

#endif

	ValidTag = FGameplayTag::RequestGameplayTag(FName(TEXT("NPC.Patrol.Route.Valid")));
	InvalidTag = FGameplayTag::RequestGameplayTag(FName(TEXT("NPC.Patrol.Route.Invalid")));
	VacancyTag = FGameplayTag::RequestGameplayTag(FName(TEXT("NPC.Patrol.Route.Vacancy")));
	NoVacancyTag = FGameplayTag::RequestGameplayTag(FName(TEXT("NPC.Patrol.Route.NoVacancy")));
}


void ACT_PatrolRoute::BeginPlay()
{
	Super::BeginPlay();
	if (ValidatePatrolRouteData())
	{
		GeneratePatrolRouteInformationPatrolPath();
	}
}


void ACT_PatrolRoute::GeneratePatrolRouteInformationPatrolPath()
{
	PatrolRouteInformation.Empty();
	
	if (PatrolRouteType == ECT_PatrolRouteType::Node && PatrolNodesInput.Num() > 0)
	{
		for (FCTPatrolNodeActorDefinition NodeDefinition : PatrolNodesInput)
		{
			
			FCTPatrolNodeNPCTaskDefinition TempTask;
			TempTask = NodeDefinition.PatrolNode->PatrolNodeTask;
			FTransform TempNodeTransform = FTransform(NodeDefinition.PatrolNode->GetActorRotation(), NodeDefinition.PatrolNode->GetActorLocation(), FVector(1.0f));
			TempTask.NodeTransform = TempNodeTransform;

			PatrolRouteInformation.Add(TempTask);
		}
	}

	VolumePoints.Empty();
	
	if (PatrolRouteType == ECT_PatrolRouteType::Volume && IsValid(PatrolVolume))
	{

		VolumePoints = GeneratePoissonPoints2D(MinDistanceBetweenNodes, NodeCountWithinVolume);
		
		Algo::RandomShuffle(VolumePoints);

		for (int i = 0; i < VolumePoints.Num(); i++)
		{
			FCTPatrolNodeNPCTaskDefinition TempTask;
			TempTask.Task = ECT_PatrolNodeNPCTask::WalkThrough;
			TempTask.bOverrideMoveSpeed = false;
			TempTask.NodeTransform = FTransform(FRotator(0,0,0),VolumePoints[i], FVector(1.0f));

			PatrolRouteInformation.Add(TempTask);
		}
	}
}

int ACT_PatrolRoute::GetClosestPatrolNodeIndex(FVector ActorLocation)
{
	int ClosestNodeIndex = -1;
	float ClosestDistance = FLT_MAX;

	for (int i = 0; i < PatrolRouteInformation.Num(); i++)
	{
		FVector NodeLocation = PatrolRouteInformation[i].NodeTransform.GetLocation();
		if (ClosestDistance > FVector::Dist(NodeLocation, PatrolRouteInformation[i].NodeTransform.GetLocation()))
		{
			ClosestDistance = FVector::Dist(NodeLocation, PatrolRouteInformation[i].NodeTransform.GetLocation());
			ClosestNodeIndex = i;
		}
	}

	return ClosestNodeIndex;
}

void ACT_PatrolRoute::NPCEnteringPatrol()
{
	CurrentOccupancy++;
	
	if (CurrentOccupancy == MaxOccupants)
	{
		this->Tags.Add(NoVacancyTag.GetTagName());
		this->Tags.Remove(VacancyTag.GetTagName());
	}
}

void ACT_PatrolRoute::NPCExitingPatrol()
{
	CurrentOccupancy--;
	
	if (CurrentOccupancy < MaxOccupants || this->Tags.Find(NoVacancyTag.GetTagName()) != INDEX_NONE)
	{
		this->Tags.Remove(NoVacancyTag.GetTagName());
		this->Tags.Add(VacancyTag.GetTagName());
	}
}

void ACT_PatrolRoute::UpdatePatrolNodeConnection()
{
	for (int i = 0; i < PatrolNodesInput.Num(); i++)
	{
		if (IsValid(PatrolNodesInput[i].PatrolNode))
		{
			PatrolNodesInput[i].PatrolNode->AddPatrolRouteAsOwner(this);
		}
	}
}


void ACT_PatrolRoute::SelectPatrolNodes()
{
#if WITH_EDITOR
	
	if (GEditor)
	{
		USelection* SelectedActors = GEditor->GetSelectedActors();

		GEditor->BeginTransaction(FText::FromString("Select Patrol Nodes"));

		// We want the last actor selected to be the Patrol Route, so the Gizmo is centered there
		// So we need to unselect this Route
		GEditor->SelectActor(this, false, true);
		
		for (FCTPatrolNodeActorDefinition NodeActorDefinition : PatrolNodesInput)
		{
			if (NodeActorDefinition.PatrolNode)
			{
				GEditor->SelectActor(NodeActorDefinition.PatrolNode, true, true);
			}
		}
		GEditor->SelectActor(this, true, true);
		GEditor->EndTransaction();
	}
#endif
}

void ACT_PatrolRoute::OnSelectEvent(UObject* SelectedObject)
{
	if (USelection* SelectionData = Cast<USelection>(SelectedObject))
	{
		TArray<TWeakObjectPtr<UObject>> OutSelectedObjects;
		SelectionData->GetSelectedObjects(OutSelectedObjects);
		
		if (OutSelectedObjects.Num() > 0)
		{
			bool bFoundRelevantActorThisPass = false;
			
			for (TWeakObjectPtr<UObject> Object : OutSelectedObjects)
			{
				if (Object == this)
				{
					bRelevantActorSelected = true;
					bFoundRelevantActorThisPass = true;
				}
			}
			if (!bFoundRelevantActorThisPass)
			{
				bOtherActorSelected = true;
			}
		}
	}
	if (bRelevantActorSelected && bOtherActorSelected)
	{
		UpdatePatrolInfo();
		bRelevantActorSelected = false;
		bOtherActorSelected = false;
	}
}

void ACT_PatrolRoute::UpdatePatrolInfo()
{
#if WITH_EDITORONLY_DATA
	if (ValidatePatrolRouteData())
	{
		GeneratePatrolRouteInformationPatrolPath();
		UpdatePatrolNodeConnection();
	}
#endif
}

void ACT_PatrolRoute::VolumeNodesCycle()
{
#if WITH_EDITORONLY_DATA

	if (PatrolRouteInformation.Num() > 0 && PatrolRouteType == ECT_PatrolRouteType::Volume)
	{
		TArray<FCTPatrolNodeNPCTaskDefinition> TempPatrolRoute;
		
		for (int i = 1; i < PatrolRouteInformation.Num(); i++)
		{
			TempPatrolRoute.Add(PatrolRouteInformation[i]);
		}

		TempPatrolRoute.Add(PatrolRouteInformation[0]);

		PatrolRouteInformation = TempPatrolRoute;
	}

#endif
}


bool ACT_PatrolRoute::IsPointInsideRotatedBox(FVector Point)
{
	FTransform ProjectedTransform = PatrolVolume->GetActorTransform();
	FBox BoxBounds = PatrolVolume->BoxComponent->CalcBounds(GetActorTransform()).GetBox();
	
	FBoxSphereBounds LocalBounds = PatrolVolume->BoxComponent->CalcBounds(FTransform::Identity);
	FBox LocalBox = LocalBounds.GetBox();
	
	FVector LocalPoint = PatrolVolume->GetActorTransform().InverseTransformPosition (Point);
	
	return LocalBox.IsInside(LocalPoint);
}

struct FGridCell
{
    int32 Index = -1; // Index into the Results array, -1 means empty
};

TArray<FVector> ACT_PatrolRoute::GeneratePoissonPoints2D(float MinDistance, int32 NumOfPointsToGenerate)
{
    TArray<FVector> FinalPoints;

	if (!IsValid(PatrolVolume))
	{
		UE_LOG(LogNPCPatrolRoute, Warning, TEXT("Route %s doesn't have a Patrol Volume"), *GetName());
		return FinalPoints;
	}

	UNavigationSystemV1* NavSys = FNavigationSystem::GetCurrent<UNavigationSystemV1>(GetWorld());

	if (!IsValid(NavSys))
	{
		UE_LOG(LogNPCPatrolRoute, Warning, TEXT("Route %s trying to create Volume Nodes cannot find Nav System"), *GetName());
		return FinalPoints;
	}

    FBox BoxBounds = PatrolVolume->BoxComponent->CalcBounds(GetActorTransform()).GetBox();
	FVector Origin = BoxBounds.Min;
    FVector Extent = BoxBounds.GetSize();

    float CellSize = MinDistance / FMath::Sqrt(2.0f);

    int32 GridWidth = FMath::CeilToInt(Extent.X / CellSize);
    int32 GridHeight = FMath::CeilToInt(Extent.Y / CellSize);
	TArray<int32> Grid;
    Grid.Init(-1, GridWidth * GridHeight);

    TArray<int32> ActiveList;

    // Helper to get 2D Grid Index
    auto GetGridIndex = [&](const FVector& Loc) -> int32 {
        int32 X = (Loc.X - Origin.X) / CellSize;
        int32 Y = (Loc.Y - Origin.Y) / CellSize;
        if (X < 0 || X >= GridWidth || Y < 0 || Y >= GridHeight) return -1;
        return X + Y * GridWidth;
    };

	FVector InitialPoint;

    bool bFoundStart = false;
    for (int i = 0; i < 100; i++)
    {
        InitialPoint = UKismetMathLibrary::RandomPointInBoundingBox(BoxBounds.GetCenter(), BoxBounds.GetExtent());
        if (IsPointInsideRotatedBox(InitialPoint))
        {
        	FNavLocation ProjectedLocation;
        	if (NavSys->ProjectPointToNavigation(InitialPoint, ProjectedLocation))
        	{
        		InitialPoint = ProjectedLocation.Location;
        		bFoundStart = true;
        		break;
        	}
        }
    }

    if (!bFoundStart)
    {
	    return FinalPoints;
    }

	float VolumeFloorActual = UCT_Statics::CalculateVolumeBottomEdge(PatrolVolume, 0.2f);

    ActiveList.Add(0);
    FinalPoints.Add(InitialPoint);

    int32 StartGridIdx = GetGridIndex(InitialPoint);
    if (Grid.IsValidIndex(StartGridIdx)) Grid[StartGridIdx] = 0;

    while (ActiveList.Num() > 0 && (NumOfPointsToGenerate <= 0 || FinalPoints.Num() < NumOfPointsToGenerate))
    {
        int32 RandIndex = FMath::RandRange(0, ActiveList.Num() - 1);
        int32 PointIndex = ActiveList[RandIndex];
        FVector BasePoint = FinalPoints[PointIndex];

        bool bFoundCandidate = false;

        // Try 30 attempts to find a neighbor
        for (int32 k = 0; k < 30; k++)
        {
            FVector RandomDir = FMath::VRand(); // Random unit vector
        	float RandomDist = FMath::RandRange(MinDistance, 2.0f * MinDistance);
            
            FVector Candidate;
            Candidate.X = BasePoint.X + (RandomDir.X * RandomDist);
            Candidate.Y = BasePoint.Y + (RandomDir.Y * RandomDist);
            Candidate.Z = VolumeFloorActual;

            // Optimization: Fast Bounds Check (2D)
            if (Candidate.X < BoxBounds.Min.X || Candidate.X > BoxBounds.Max.X ||
                Candidate.Y < BoxBounds.Min.Y || Candidate.Y > BoxBounds.Max.Y)
            {
                continue;
            }

            if (!IsPointInsideRotatedBox(Candidate))
            {
	            continue;
            }
        	
        	FNavLocation ProjectedLocation;
        	if (!NavSys->ProjectPointToNavigation(Candidate, ProjectedLocation))
        	{
				continue;
        	}
	       
        	Candidate = ProjectedLocation.Location;
        	
            // Neighbor Check (2D Grid)
            int32 CandGridX = (Candidate.X - Origin.X) / CellSize;
            int32 CandGridY = (Candidate.Y - Origin.Y) / CellSize;
            bool bTooClose = false;

            // Check 5x5 area around cell (covers radius of 2 cells)
            int32 SearchStartX = FMath::Max(0, CandGridX - 2);
            int32 SearchEndX = FMath::Min(GridWidth - 1, CandGridX + 2);
            int32 SearchStartY = FMath::Max(0, CandGridY - 2);
            int32 SearchEndY = FMath::Min(GridHeight - 1, CandGridY + 2);

            for (int32 y = SearchStartY; y <= SearchEndY; y++)
            {
                for (int32 x = SearchStartX; x <= SearchEndX; x++)
                {
                    int32 NeighborIdx = Grid[x + y * GridWidth];
                    if (NeighborIdx != -1)
                    {
                        // 2D Distance Check
                        float DistSq = FVector::DistSquaredXY(Candidate, FinalPoints[NeighborIdx]);
                        if (DistSq < MinDistance * MinDistance)
                        {
                            bTooClose = true;
                            goto EndNeighborCheck;
                        }
                    }
                }
            }
            EndNeighborCheck:

            if (!bTooClose)
            {
                ActiveList.Add(FinalPoints.Num());
                FinalPoints.Add(Candidate);

                int32 NewGridIdx = GetGridIndex(Candidate);
                if (Grid.IsValidIndex(NewGridIdx)) Grid[NewGridIdx] = FinalPoints.Num() - 1;

                bFoundCandidate = true;
                
                if (NumOfPointsToGenerate > 0 && FinalPoints.Num() >= NumOfPointsToGenerate) return FinalPoints;
                
                break;
            }
        }

        if (!bFoundCandidate)
        {
            ActiveList.RemoveAtSwap(RandIndex);
        }
    }
	
    return FinalPoints;
}

bool ACT_PatrolRoute::ValidatePatrolRouteData()
{
	/*
	 * Trying something here, need to validate the nodes/volumes feeding into the Patrol Path
	 * Normally that would occur above in the Generate function, but I think that makes the function hard to read
	 * This requires a second iteration through the array, but eventually I want to try and move the validation to happen in-editor, not at run time
	 */
	
	if (PatrolRouteType == ECT_PatrolRouteType::Node && (PatrolNodesInput.Num() <= 0))
	{
		UE_LOG(LogNPCPatrolRoute, Error, TEXT("Patrol Route, %s, is Node Type, but has no node actors"), *GetName())
		return false;
	}

	if (PatrolRouteType == ECT_PatrolRouteType::Volume && PatrolVolume == nullptr)
	{
		UE_LOG(LogNPCPatrolRoute, Error, TEXT("Patrol Route, %s, is Volume Type, but has no valid volume"), *GetName())
		return false;
	}

	if (PatrolRouteType == ECT_PatrolRouteType::Volume && NodeCountWithinVolume <= 1)
	{
		UE_LOG(LogNPCPatrolRoute, Error, TEXT("Patrol Route, %s, is Volume Type and needs to request more than 1 position"), *GetName())
		return false;
	}
	
	if (PatrolRouteType == ECT_PatrolRouteType::Node)
	{
		for (FCTPatrolNodeActorDefinition NodeActorDefinition : PatrolNodesInput)
		{
			if (NodeActorDefinition.PatrolNode == nullptr)
			{
				UE_LOG(LogNPCPatrolRoute, Error, TEXT("Patrol Route, %s, has an invalid patrol node"), *GetName())
				return false;
			}

			if (!NodeActorDefinition.PatrolNode->ValidatePatrolNodeTaskData())
			{
				UE_LOG(LogNPCPatrolRoute, Error, TEXT("Patrol Route, %s, has a patrol node with invalid data"), *GetName())
				return false;
			}

			if (UNavigationSystemV1* NavSys = FNavigationSystem::GetCurrent<UNavigationSystemV1>(GetWorld()))
			{
				FNavLocation ProjectedLocation;
				if (!NavSys->ProjectPointToNavigation(NodeActorDefinition.PatrolNode->GetActorLocation(), ProjectedLocation))
				{
					UE_LOG(LogNPCPatrolRoute, Warning, TEXT("Node %s in Route %s is not on NavMesh"), *NodeActorDefinition.PatrolNode->GetName(), *GetName());
					return false;
				}
				
				NodeActorDefinition.NodeTransform = FTransform(NodeActorDefinition.PatrolNode->GetActorRotation(), ProjectedLocation.Location, FVector(1.0f));
			}
		}
	}

	if (PatrolRouteType == ECT_PatrolRouteType::Volume)
	{

		if (PatrolVolume->BoxComponent->GetUnscaledBoxExtent().X <= MIN_VOLUME_EXTENT || PatrolVolume->BoxComponent->GetUnscaledBoxExtent().Y <= MIN_VOLUME_EXTENT)
		{
			UE_LOG(LogNPCPatrolRoute, Warning, TEXT("Volume in Route %s needs to be larger than %f in X and Y"), *GetName(), MIN_VOLUME_EXTENT);
			return false;
		}
		
		float VolumeFloor = UCT_Statics::CalculateVolumeBottomEdge(PatrolVolume, 0.2f);

		if (UNavigationSystemV1* NavSys = FNavigationSystem::GetCurrent<UNavigationSystemV1>(GetWorld()))
		{
			FNavLocation ProjectedLocation;
			if (!NavSys->ProjectPointToNavigation(FVector(PatrolVolume->GetActorLocation().X, PatrolVolume->GetActorLocation().Y, VolumeFloor), ProjectedLocation))
			{
				UE_LOG(LogNPCPatrolRoute, Warning, TEXT("Volume in Route %s is not on NavMesh"), *GetName());
				return false;
			}
		}
	}
	
	return true;
}
