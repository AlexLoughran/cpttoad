// Fill out your copyright notice in the Description page of Project Settings.


#include "CT_SpawnerObject.h"

#include "Algo/RandomShuffle.h"
#include "CaptainToad/Data/CT_SpawningDataAsset.h"
#include "CaptainToad/GameLogic/Subsystems/CT_SpawningWorldSubsystem.h"
#include "CaptainToad/NPC/CT_CharacterNPC.h"
#include "Components/BoxComponent.h"
#include "Components/CapsuleComponent.h"
#include "NavigationSystem.h"
#include "Volumes/CT_AreaVolume.h"

DEFINE_LOG_CATEGORY(LogSpawnerObject)

// Because we're using the Nav Sys and Nav Mesh during SetSpawnSpots, we have to call all this logic on Begin Play
void ACT_SpawnerObject::BeginPlay()
{
	Super::BeginPlay();

	UWorld* TheWorld = GetWorld();
	UCT_SpawningWorldSubsystem* SpawningWorldSubsystem = GetWorld()->GetSubsystem<UCT_SpawningWorldSubsystem>();
	if (!IsValid(SpawningWorldSubsystem) || !ValidateSelf() || !IsValid(TheWorld))
	{
		return;
	}

	// Takes all SpawnerObjectConfigInstances and populates the SpawnGroupMap with Partial Groups and Location Data needed to finalize the Groups
	SetSpawnGroupsMap();

	// Takes the SpawnGroupMap and fills in the SpawnGroups' Spot Array - tossing out any with invalid data
	for (const auto It : SpawningGroupsMap)
	{
		SetSpawnSpots(It.Key);
	}
	

	if (SpawningGroups.Num() >= 0)
	{
		for (UCT_SpawningGroupWrapper* Group : SpawningGroups)
		{
			SpawningWorldSubsystem->AddSpawningGroup(Group);
		}
	}
	else
	{
		UE_LOG(LogSpawnerObject, Error, TEXT("%s produced no valid Spawning Groups"),*this->GetName());
	}

	SpawningWorldSubsystem->NotifySubsystemThatSpawnerIsFinishedSettingUp();
}


void ACT_SpawnerObject::SetSpawnGroupsMap()
{
	TObjectPtr<UCT_SpawningGroupWrapper> SpawnerArrayNPCGroup = nullptr;
	TObjectPtr<UCT_SpawningGroupWrapper> SpawnerArrayObjectGroup = nullptr;
	TObjectPtr<UCT_SpawningGroupWrapper> SpawnerVolumeNPCGroup = nullptr;
	TObjectPtr<UCT_SpawningGroupWrapper> SpawnerVolumeObjectGroup = nullptr;
	
	for (const FCTSpawnerObjectConfigInstance& SpawnerConfig : SpawnerObjectConfigs)
	{
		if (!ValidateSpawnerObjectConfigInstance(SpawnerConfig) || !GetWorld()->GetSubsystem<UCT_SpawningWorldSubsystem>()->ValidateSpawningDataAsset(SpawnerConfig.SpawnDataAsset))
		{
			continue;
		}
		
		// Spawner Configs that use Array defined locations on the Spawner Object are combined into One of Two Spawner Groups
		// This can happen over multiple loops, so we have to keep track of which Group is for NPCs and which is for Objects
		if (SpawnerConfig.SpawnPositionSetting == ECT_SpawnPositionOptions::SpawnerArray && SpawnerConfig.SpawnDataAsset->TypeToSpawn == ECT_TypeToSpawn::NPC)
		{
			SpawnerArrayNPCGroup = BuildSpawnGroupFromPointer(SpawnerArrayNPCGroup, SpawnerConfig);
			
			
			if (SpawnerArrayNPCGroup != nullptr && SpawningGroupsMap.Find(SpawnerArrayNPCGroup)->LocationArray.Num() <= 0)
			{
				SpawningGroupsMap.Find(SpawnerArrayNPCGroup)->LocationArray = SpawnerLocationArray;
			}
			
		}
		// Second Group for Object Array Group
		if (SpawnerConfig.SpawnPositionSetting == ECT_SpawnPositionOptions::SpawnerArray && SpawnerConfig.SpawnDataAsset->TypeToSpawn == ECT_TypeToSpawn::Object)
		{
			SpawnerArrayObjectGroup = BuildSpawnGroupFromPointer(SpawnerArrayNPCGroup, SpawnerConfig);

			if (SpawnerArrayObjectGroup != nullptr && SpawningGroupsMap.Find(SpawnerArrayObjectGroup)->LocationArray.Num() <= 0)
			{
				SpawningGroupsMap.Find(SpawnerArrayObjectGroup)->LocationArray = SpawnerLocationArray;
			}
		}

		// Same thing with Spawner Configs that use VOLUME defined on the Spawner Object
		// One Group is for the NPC Volume Group
		if (SpawnerConfig.SpawnPositionSetting == ECT_SpawnPositionOptions::SpawnerVolume && SpawnerConfig.SpawnDataAsset->TypeToSpawn == ECT_TypeToSpawn::NPC)
		{
			SpawnerVolumeNPCGroup = BuildSpawnGroupFromPointer(SpawnerVolumeNPCGroup, SpawnerConfig);

			if (SpawnerVolumeNPCGroup != nullptr && SpawningGroupsMap.Find(SpawnerVolumeNPCGroup)->LocationVolume == nullptr)
			{
				SpawningGroupsMap.Find(SpawnerVolumeNPCGroup)->LocationVolume = SpawnerLocationVolume;
			}
			
		}
		// Second Group for Object Volume Group
		if (SpawnerConfig.SpawnPositionSetting == ECT_SpawnPositionOptions::SpawnerVolume && SpawnerConfig.SpawnDataAsset->TypeToSpawn == ECT_TypeToSpawn::Object)
		{
			SpawnerVolumeObjectGroup = BuildSpawnGroupFromPointer(SpawnerVolumeObjectGroup, SpawnerConfig);
			
			if (SpawnerVolumeObjectGroup != nullptr && SpawningGroupsMap.Find(SpawnerVolumeObjectGroup)->LocationVolume == nullptr)
			{
				SpawningGroupsMap.Find(SpawnerVolumeObjectGroup)->LocationVolume = SpawnerLocationVolume;
			}
		}
		
		// Additional Spawning Groups are built using a single Spawner Config, then never added to 
		if (SpawnerConfig.SpawnPositionSetting == ECT_SpawnPositionOptions::InstanceArray || SpawnerConfig.SpawnPositionSetting == ECT_SpawnPositionOptions::InstanceVolume)
		{
			UCT_SpawningGroupWrapper* TempSpawnGroupPointer = BuildSpawnGroupFromPointer(nullptr, SpawnerConfig);
			
			if (IsValid(TempSpawnGroupPointer))
			{
				if (SpawnerConfig.SpawnPositionSetting == ECT_SpawnPositionOptions::InstanceArray)
				{
					FCTSpawnLocationStorage TempStorage = FCTSpawnLocationStorage(SpawnerConfig.InstanceLocationArray, nullptr);
					SpawningGroupsMap.Add(TempSpawnGroupPointer,TempStorage);
				}
				else
				{
					TArray<TObjectPtr<AActor>> EmptyActorArray;
					FCTSpawnLocationStorage TempStorage = FCTSpawnLocationStorage(EmptyActorArray, SpawnerConfig.InstanceLocationVolume);
					SpawningGroupsMap.Add(TempSpawnGroupPointer,TempStorage);
				}
			}
		}
	}
}

UCT_SpawningGroupWrapper* ACT_SpawnerObject::BuildSpawnGroupFromPointer(UCT_SpawningGroupWrapper* GroupWrapper, const FCTSpawnerObjectConfigInstance& SpawnerConfig)
{
	// This function handles adding the new Spawn Group to the Spawn Group Map
	if (GroupWrapper == nullptr)
	{
		GroupWrapper = NewObject<UCT_SpawningGroupWrapper>();
		SpawningGroupsMap.Add(GroupWrapper);
	}
	for (int i = 0; i < SpawnerConfig.SpawnAmount; i++)
	{
		GroupWrapper->SpawningGroupStruct.SpawningDataAssets.Add(SpawnerConfig.SpawnDataAsset);
	}
	
	SetMaxEntitySize(SpawnerConfig, GroupWrapper->SpawningGroupStruct.MaxSpawnExtent);

	if (GroupWrapper->SpawningGroupStruct.SpawnPositionSetting == ECT_SpawnPositionOptions::ECT_Max)
	{
		GroupWrapper->SpawningGroupStruct.SpawnPositionSetting = SpawnerConfig.SpawnPositionSetting;
	}
	if (GroupWrapper->SpawningGroupStruct.TriggerOption == ECT_SpawnTriggerOptions::ECT_Max)
	{
		GroupWrapper->SpawningGroupStruct.TriggerOption = TriggerOption;
		GroupWrapper->SpawningGroupStruct.SpawnTriggerVolume = SpawnTriggerVolume;
	}
	if (GroupWrapper->SpawningGroupStruct.TypeToSpawn == ECT_TypeToSpawn::ECT_Max)
	{
		GroupWrapper->SpawningGroupStruct.TypeToSpawn = SpawnerConfig.SpawnDataAsset->TypeToSpawn;
	}

	return GroupWrapper;
}


void ACT_SpawnerObject::SetMaxEntitySize(const FCTSpawnerObjectConfigInstance& SpawnerConfig, FCTSpawnExtent& CurrentMaxEntitySize)
{
	// Simplifying everything to a capsule shape for size comparison as we're likely to only use this for characters
	if (SpawnerConfig.SpawnDataAsset->NPCClass != nullptr)
	{
		ACT_CharacterNPC* CDO = SpawnerConfig.SpawnDataAsset->NPCClass->GetDefaultObject<ACT_CharacterNPC>();
		if (CDO != nullptr)
		{
			// Note: we're not finding the Max Area of a single object, but the largest Radius and largest HalfHeight that exist in the Spawn List
			CurrentMaxEntitySize.Radius = FMath::Max(CurrentMaxEntitySize.Radius, CDO->GetCapsuleComponent()->GetScaledCapsuleRadius());
			CurrentMaxEntitySize.HalfHeight = FMath::Max(CurrentMaxEntitySize.HalfHeight, CDO->GetCapsuleComponent()->GetScaledCapsuleHalfHeight());
		}
	}
	if (SpawnerConfig.SpawnDataAsset->ObjectClass != nullptr)
	{
		AActor* CDO = SpawnerConfig.SpawnDataAsset->ObjectClass->GetDefaultObject<AActor>();
		if (CDO != nullptr)
		{
			FBox Box = CDO->CalculateComponentsBoundingBoxInLocalSpace();
			float TempRadius = FMath::Max(Box.GetExtent().X,Box.GetExtent().Y);
			float TempHalfHeight= Box.GetExtent().Z;
			CurrentMaxEntitySize.Radius = FMath::Max(CurrentMaxEntitySize.Radius,TempRadius);
			CurrentMaxEntitySize.HalfHeight = FMath::Max(CurrentMaxEntitySize.HalfHeight,TempHalfHeight);
		}
	}
}

void ACT_SpawnerObject::SetSpawnSpots(UCT_SpawningGroupWrapper* SpawningGroupWrapper)
{
	// @CT TODO:
	//This function shouldn't be Adding the Wrappers to the Spawning Groups Array - it's confusing that it does this
	
	if (SpawningGroupWrapper->SpawningGroupStruct.SpawnPositionSetting == ECT_SpawnPositionOptions::SpawnerVolume || SpawningGroupWrapper->SpawningGroupStruct.SpawnPositionSetting == ECT_SpawnPositionOptions::InstanceVolume)
	{
		if (CalculateSpawnSpotsFromVolume(SpawningGroupWrapper->SpawningGroupStruct, SpawningGroupsMap.Find(SpawningGroupWrapper)->LocationVolume))
		{
			SpawningGroups.Add(SpawningGroupWrapper);
		}
		return;
	}
	if (SpawningGroupWrapper->SpawningGroupStruct.SpawnPositionSetting == ECT_SpawnPositionOptions::SpawnerArray || SpawningGroupWrapper->SpawningGroupStruct.SpawnPositionSetting == ECT_SpawnPositionOptions::InstanceArray)
	{
		if (CalculateSpawnSpotsFromActorArray(SpawningGroupWrapper->SpawningGroupStruct, SpawningGroupsMap.Find(SpawningGroupWrapper)->LocationArray))
		{
			SpawningGroups.Add(SpawningGroupWrapper);
		}
	}
}

bool ACT_SpawnerObject::CalculateSpawnSpotsFromActorArray(FCTSpawningGroup& SpawningGroup, TArray<TObjectPtr<AActor>>& ActorArray)
{
	int count = 0;
	
	// @CT TODO:
	// Sort the Spawning Data Assets by type (NPC and Static Actors in separate groups) then skip the Nav Mesh check for Static Actors
	for (AActor* Actor : ActorArray)
	{
		if (IsValid(Actor))
		{
			if (SpawningGroup.TypeToSpawn == ECT_TypeToSpawn::NPC)
			{
				FNavLocation OutProjectedLocation;
				UNavigationSystemV1* NavSys = FNavigationSystem::GetCurrent<UNavigationSystemV1>(GetWorld());
				//ANavigationData* NavData = NavSys->GetDefaultNavDataInstance();
				if (NavSys != nullptr)
				{
					FVector Location = Actor->GetActorLocation();
				
					//NavSys->ProjectPointToNavigation(Location,OutProjectedLocation)
					if (!NavSys->ProjectPointToNavigation(Location,OutProjectedLocation))
					{
						UE_LOG(LogSpawnerObject, Warning, TEXT("A Spawn location is not above the nav mesh and will not be used"));
						continue;
					}
					count++;
					FCTSpawnSpot SpawnSpot = FCTSpawnSpot(count,FTransform(FRotator(0.0f, Actor->GetActorRotation().Yaw, 0.0f),OutProjectedLocation.Location, FVector(1,1,1)));
					SpawningGroup.SpawnSpots.Add(SpawnSpot);
				}
			}
			else
			{
				count++;
				FCTSpawnSpot SpawnSpot = FCTSpawnSpot(count,FTransform(FRotator(0.0f, Actor->GetActorRotation().Yaw, 0.0f),Actor->GetActorLocation(), FVector(1,1,1)));
				SpawningGroup.SpawnSpots.Add(SpawnSpot);
			}
		}
	}

	if (SpawningGroup.SpawnSpots.Num() <= 0)
	{
		UE_LOG(LogSpawnerObject, Warning, TEXT("Spawner Object, %s, is using an Actor Array that has no valid spawning positions"), *this->GetName());
		return false;
	}
	else
	{
		Algo::RandomShuffle(SpawningGroup.SpawnSpots);
	}
	return true;
}

bool ACT_SpawnerObject::CalculateSpawnSpotsFromVolume(FCTSpawningGroup& SpawningGroup, ACT_AreaVolume* Volume)
{
	// Setting the floor about 10% of Z-Extent above the bottom edge of the volume, in case the volume is 'buried' into the terrain a bit
	float VolumeFloorActual = (Volume->GetActorLocation().Z - Volume->BoxComponent->GetUnscaledBoxExtent().Z) + (Volume->BoxComponent->GetUnscaledBoxExtent().Z * 0.2f);

	// These Edges are Relative or Local Values
	float BottomEdgeY = -1.0 * Volume->BoxComponent->GetUnscaledBoxExtent().Y;
	float LeftEdgeX = -1.0 * Volume->BoxComponent->GetUnscaledBoxExtent().X;
	
	const float Radius = SpawningGroup.MaxSpawnExtent.Radius * RADIUS_BUFFER; 
	const float Diameter = 2.0f * Radius;
	const float RowHeight = Radius * FMath::Sqrt(3.0f);
	
	TArray<FVector> LocalCenters;
	
	if (Radius <= 0.0f)
	{
		UE_LOG(LogSpawnerObject, Warning, TEXT("Spawner Object, %s, is trying to spawn objects with an invalid radius"), *this->GetName());
		return false;
	}
	
	
	float CurrentY = BottomEdgeY + Radius; 
	int32 RowIndex = 0;

	// Loop through Y (Rows)
	while (CurrentY <= ((BottomEdgeY * -1.0f) - Radius))
	{
		bool bIsOffsetRow = (RowIndex % 2 != 0);
		float CurrentX = bIsOffsetRow ? (LeftEdgeX + (Radius + Radius)) : (LeftEdgeX + Radius);

		// Loop through X (Columns)
		while (CurrentX <= ((LeftEdgeX * -1.0f) - Radius))
		{
			// Again, creating a local center, still need to rotate and translate to world space
			FVector NewCenter = FVector(CurrentX, CurrentY, 0.0f);
			LocalCenters.Add(NewCenter);

			// Move to next spot in the row
			CurrentX += Diameter;
		}
		CurrentY += RowHeight;
		RowIndex++;
	}

	Algo::RandomShuffle(LocalCenters);
	int count = 0;
	if (SpawningGroup.TypeToSpawn == ECT_TypeToSpawn::NPC)
	{
		for (FVector Center : LocalCenters)
		{
			FVector TempVector = Volume->GetActorRotation().RotateVector(Center);
			FVector NewCenter = FVector(TempVector.X + Volume->GetActorLocation().X,TempVector.Y + Volume->GetActorLocation().Y, VolumeFloorActual); 

		
			FNavLocation OutProjectedLocation;
			UNavigationSystemV1* NavSys = FNavigationSystem::GetCurrent<UNavigationSystemV1>(GetWorld());

			if (NavSys->ProjectPointToNavigation(NewCenter,OutProjectedLocation))
			{
				count++;
				float RandomYaw = FMath::FRandRange(-180.0f, 180.0f);
				FCTSpawnSpot SpawnSpot = FCTSpawnSpot(count,FTransform(FRotator(0.0f, RandomYaw, 0.0f),OutProjectedLocation.Location, FVector(1,1,1)));
				SpawningGroup.SpawnSpots.Add(SpawnSpot);
			}
		}
	}
	else
	{
		for (FVector Center : LocalCenters)
		{
			FVector TempVector = Volume->GetActorRotation().RotateVector(Center);
			FVector NewCenter = FVector(TempVector.X + Volume->GetActorLocation().X,TempVector.Y + Volume->GetActorLocation().Y, VolumeFloorActual);

			count++;
			float RandomYaw = FMath::FRandRange(-180.0f, 180.0f);
			FCTSpawnSpot SpawnSpot = FCTSpawnSpot(count,FTransform(FRotator(0.0f, RandomYaw, 0.0f),NewCenter, FVector(1,1,1)));
			SpawningGroup.SpawnSpots.Add(SpawnSpot);
		}
	}
	
	if (SpawningGroup.SpawnSpots.Num() <= 0)
	{
		UE_LOG(LogSpawnerObject, Warning, TEXT("Spawner Object, %s, is using a Spawn Area Volume that does not overlap with ANY valid positions on the Nav Mesh"), *this->GetName());
		return false;
	}

	return true;
}


bool ACT_SpawnerObject::ValidateSelf()
{
	if (TriggerOption == ECT_SpawnTriggerOptions::ECT_Max)
	{
		UE_LOG(LogSpawnerObject, Error, TEXT("The Spawner Object, %s, has no defined trigger option"), *this->GetName());
		return false;
	}

	if (TriggerOption == ECT_SpawnTriggerOptions::VolumeCollision && SpawnTriggerVolume == nullptr)
	{
		UE_LOG(LogSpawnerObject, Error, TEXT("The Spawner Object, %s, is set to Spawn with Volume Collision, but has no Volume assigned"), *this->GetName());
		return false;
	}
	
	return true;
}

bool ACT_SpawnerObject::ValidateSpawnerObjectConfigInstance(const FCTSpawnerObjectConfigInstance& SpawnerConfig)
{
	if (SpawnerConfig.SpawnPositionSetting == ECT_SpawnPositionOptions::ECT_Max)
	{
		UE_LOG(LogSpawnerObject, Warning, TEXT("A Spawner Object Config Instance on %s has an invalid Spawn Position Setting"), *this->GetName());
		return false;
	}
	if (SpawnerConfig.SpawnPositionSetting == ECT_SpawnPositionOptions::InstanceArray && SpawnerConfig.InstanceLocationArray.Num() <= 0)
	{
		UE_LOG(LogSpawnerObject, Warning, TEXT("A Spawner Object Config Instance on %s is set to use Positions from Instance Array, but that array is empty"), *this->GetName());
		return false;
	}
	if (SpawnerConfig.SpawnPositionSetting == ECT_SpawnPositionOptions::SpawnerArray && SpawnerLocationArray.Num() <= 0)
	{
		UE_LOG(LogSpawnerObject, Warning, TEXT("A Spawner Object Config Instance on %s is set to use Positions from Spawner Array, but that array is empty"), *this->GetName());
		return false;
	}
	if (SpawnerConfig.SpawnPositionSetting == ECT_SpawnPositionOptions::InstanceVolume && !IsValid(SpawnerConfig.InstanceLocationVolume))
	{
		UE_LOG(LogSpawnerObject, Warning, TEXT("A Spawner Object Config Instance on %s is set to use Positions from Instance Volume, but the Volume is null"), *this->GetName());
		return false;
	}
	if (SpawnerConfig.SpawnPositionSetting == ECT_SpawnPositionOptions::SpawnerVolume && !IsValid(SpawnerLocationVolume))
	{
		UE_LOG(LogSpawnerObject, Warning, TEXT("A Spawner Object Config Instance on %s is set to use Positions from Spawner Volume, but the volume is null"), *this->GetName());
		return false;
	}
	if (SpawnerConfig.SpawnPositionSetting == ECT_SpawnPositionOptions::InstanceVolume)
	{
		FVector VolumeMeasurements = SpawnerConfig.InstanceLocationVolume->BoxComponent->GetUnscaledBoxExtent();
		if (VolumeMeasurements.X <= MIN_VOLUME_EXTENT || VolumeMeasurements.Y <= MIN_VOLUME_EXTENT)
		{
			UE_LOG(LogSpawnerObject, Warning, TEXT("A Spawner Object Config Instance on %s is set to use Positions from an Instance Volume, but the volume is too small"), *this->GetName());
			return false;
		}
	}
	if (SpawnerConfig.SpawnPositionSetting == ECT_SpawnPositionOptions::SpawnerVolume)
	{
		FVector VolumeMeasurements = SpawnerLocationVolume->BoxComponent->GetUnscaledBoxExtent();
		if (VolumeMeasurements.X <= MIN_VOLUME_EXTENT || VolumeMeasurements.Y <= MIN_VOLUME_EXTENT)
		{
			UE_LOG(LogSpawnerObject, Warning, TEXT("A Spawner Object Config Instance on %s is set to use Positions from a Spawner Volume, but the volume is too small"), *this->GetName());
			return false;
		}
	}
	
	
	return true;
}
