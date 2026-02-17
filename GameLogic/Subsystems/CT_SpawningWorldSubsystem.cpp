// Fill out your copyright notice in the Description page of Project Settings.


#include "CT_SpawningWorldSubsystem.h"

#include "CaptainToad/Data/CT_SpawningDataAsset.h"
#include "CaptainToad/NPC/CT_CharacterNPC.h"
#include "CaptainToad/NPC/CT_NPCController.h"
#include "CaptainToad/NPC/NPCComponents/CT_PatrolComponent.h"
#include "CaptainToad/NPC/StateTree/CT_NPCStateTreeComponent.h"
#include "CaptainToad/Objects/CT_SpawnedObjectAnchorComponent.h"
#include "CaptainToad/Objects/CT_SpawnerObject.h"
#include "Kismet/GameplayStatics.h"
#include "Components/CapsuleComponent.h"

DEFINE_LOG_CATEGORY(LogSpawningSubsystem)

void UCT_SpawningWorldSubsystem::OnWorldBeginPlay(UWorld& InWorld)
{
	Super::OnWorldBeginPlay(InWorld);

	UGameplayStatics::GetAllActorsOfClass(GetWorld(),ACT_SpawnerObject::StaticClass(),SpawnerObjectArray);
}

void UCT_SpawningWorldSubsystem::NotifySubsystemThatSpawnerIsFinishedSettingUp()
{
	if (SpawnerObjectArray.Num() > 0)
	{
		SpawnerCheckInCount++;

		if (SpawnerCheckInCount == SpawnerObjectArray.Num())
		{
			int TotalActiveGroups = ActiveSpawningGroups.Num();
			for (int i = TotalActiveGroups - 1; i >= 0; i--)
			{
				if (ActiveSpawningGroups[i]->SpawningGroupStruct.TriggerOption == ECT_SpawnTriggerOptions::BeginPlay)
				{
					SpawnEntityFromGroup(ActiveSpawningGroups[i]);
					InactiveSpawningGroups.Add(ActiveSpawningGroups[i]);
					ActiveSpawningGroups.RemoveAt(i);
				}
			}
		}
	}
}

void UCT_SpawningWorldSubsystem::ActivateSpawnerUsingVolume(ACT_SpawnerVolume* Volume)
{
	int TotalActiveGroups = ActiveSpawningGroups.Num();
	for (int i = TotalActiveGroups - 1; i >= 0; i--)
	{
		if (Volume == ActiveSpawningGroups[i]->SpawningGroupStruct.SpawnTriggerVolume)
		{
			SpawnEntityFromGroup(ActiveSpawningGroups[i]);
			InactiveSpawningGroups.Add(ActiveSpawningGroups[i]);
			ActiveSpawningGroups.RemoveAt(i);
		}
	}
}

void UCT_SpawningWorldSubsystem::SpawnEntityFromGroup(UCT_SpawningGroupWrapper* SpawningGroup)
{
	if (SpawningGroup->SpawningGroupStruct.TypeToSpawn == ECT_TypeToSpawn::NPC && IsValid(SpawningGroup))
	{
		SpawnEntityNPC(SpawningGroup);
	}
	else if (SpawningGroup->SpawningGroupStruct.TypeToSpawn == ECT_TypeToSpawn::Object && IsValid(SpawningGroup))
	{
		SpawnEntityObject(SpawningGroup);
	}
}

void UCT_SpawningWorldSubsystem::SpawnEntityObject(UCT_SpawningGroupWrapper* SpawningGroup)
{
	UWorld* TheWorld = GetWorld();
	if (TheWorld)
	{
		for (UCT_SpawningDataAsset* SpawnData : SpawningGroup->SpawningGroupStruct.SpawningDataAssets)
		{
			FTransform SpawnTransform = SelectTransformFromSpawningGroup(SpawningGroup);
			FVector LocationOffset = FVector::ZeroVector;

			AActor* Object = TheWorld->SpawnActorDeferred<AActor>(SpawnData->ObjectClass, SpawnTransform, nullptr, nullptr, ESpawnActorCollisionHandlingMethod::AlwaysSpawn);
			if (UCT_SpawnedObjectAnchorComponent* AnchorComponent = Cast<UCT_SpawnedObjectAnchorComponent>(Object->GetComponentByClass(UCT_SpawnedObjectAnchorComponent::StaticClass())))
			{
				LocationOffset = FVector(AnchorComponent->GetRelativeLocation().X * -1.0f, AnchorComponent->GetRelativeLocation().Y * -1.0f, AnchorComponent->GetRelativeLocation().Z * -1.0f);
			}
			Object->AddActorLocalOffset(LocationOffset);
			//FVector AdjustedLocation = SpawnTransform.GetLocation() + LocationOffset;
			//Object->FinishSpawning(FTransform(SpawnTransform.GetRotation(),AdjustedLocation, SpawnTransform.GetScale3D()));
			Object->FinishSpawning(Object->GetTransform());
		}
	}
	else
	{
		UE_LOG(LogSpawningSubsystem, Error, TEXT("Failed to find the World when trying to Spawn an Object"));
	}
}

void UCT_SpawningWorldSubsystem::SpawnEntityNPC(UCT_SpawningGroupWrapper* SpawningGroup)
{
	UWorld* TheWorld = GetWorld();
	if (TheWorld)
	{
		for (UCT_SpawningDataAsset* SpawnData : SpawningGroup->SpawningGroupStruct.SpawningDataAssets)
		{
			FTransform SpawnTransform = SelectTransformFromSpawningGroup(SpawningGroup);

			ACT_NPCController* Controller = TheWorld->SpawnActor<ACT_NPCController>(SpawnData->ControllerClass);
			if (!IsValid(Controller))
			{
				UE_LOG(LogSpawningSubsystem, Error, TEXT("Failed to spawn an NPC Character"));
				continue;
			}
			
			FTransform AdjustedSpawnTransform = FTransform(SpawnTransform.GetRotation(), FVector(SpawnTransform.GetLocation().X, SpawnTransform.GetLocation().Y, SpawnTransform.GetLocation().Z + SpawningGroup->SpawningGroupStruct.MaxSpawnExtent.HalfHeight), SpawnTransform.GetScale3D());
			ACT_CharacterNPC* Character = TheWorld->SpawnActorDeferred<ACT_CharacterNPC>(SpawnData->NPCClass, AdjustedSpawnTransform, Controller, nullptr, ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButDontSpawnIfColliding);
			if (!IsValid(Character))
			{
				UE_LOG(LogSpawningSubsystem, Error, TEXT("Failed to spawn an NPC Character"));
				Controller->Destroy();
				continue;
			}

			// Note:
			// We don't set up the Perception Component in this class. That data is handled via the Gameplay Attributes
			
			if (UCT_NPCStateTreeComponent* StateTreeComponent = Character->GetNPCStateTreeComponent())
			{
				StateTreeComponent->SetStateTreeWithRestart(SpawnData->StateTree);
			}
			else
			{
				UE_LOG(LogSpawningSubsystem, Error, TEXT("Failed to spawn an NPC Character"));
				Controller->Destroy();
				Character->Destroy();
				continue;
			}

			
			
			Character->FinishSpawning(AdjustedSpawnTransform);
			if (UCT_PatrolComponent* PatrolComponent = Cast<UCT_PatrolComponent>(Character->GetComponentByClass<UCT_PatrolComponent>()))
			{
				PatrolComponent->bNPCShouldPatrol = SpawnData->bNPCShouldPatrol;
			}
			
			Controller->Possess(Character);
			Character->SpawningDataAsset = SpawnData;
		}
	}
	else
	{
		UE_LOG(LogSpawningSubsystem, Error, TEXT("Failed to find the World when trying to Spawn an NPC"));
	}
}

FTransform UCT_SpawningWorldSubsystem::SelectTransformFromSpawningGroup(UCT_SpawningGroupWrapper* SpawningGroup)
{
	int SpawnSpotsTotal = SpawningGroup->SpawningGroupStruct.SpawnSpots.Num();

	// If the first and last spot have the same Use Count, all counts are equal and we should choose the first spot and skip the iteration
	if (SpawningGroup->SpawningGroupStruct.SpawnSpots[0].SpotUseCount == SpawningGroup->SpawningGroupStruct.SpawnSpots[SpawnSpotsTotal - 1].SpotUseCount)
	{
		SpawningGroup->SpawningGroupStruct.SpawnSpots[0].SpotUseCount++;
		return SpawningGroup->SpawningGroupStruct.SpawnSpots[0].SpotTransform;
	}
	
	for (int i = 0; i < SpawnSpotsTotal; i++)
	{
		// Avoid array overrun issues 
		if (i == SpawnSpotsTotal - 1)
		{
			SpawningGroup->SpawningGroupStruct.SpawnSpots[i].SpotUseCount++;
			return SpawningGroup->SpawningGroupStruct.SpawnSpots[i].SpotTransform;
		}
		if (SpawningGroup->SpawningGroupStruct.SpawnSpots[i].SpotUseCount != SpawningGroup->SpawningGroupStruct.SpawnSpots[i + 1].SpotUseCount)
		{
			SpawningGroup->SpawningGroupStruct.SpawnSpots[i + 1].SpotUseCount++;
			return SpawningGroup->SpawningGroupStruct.SpawnSpots[i + 1].SpotTransform;
		}
	}

	UE_LOG(LogSpawningSubsystem, Warning, TEXT("The Spawning World Subsystem was not able to find a Spawn Spot inside a Spawning Group"));
	return FTransform();
}

void UCT_SpawningWorldSubsystem::AddSpawningGroup(UCT_SpawningGroupWrapper* SpawningGroup)
{
	if (IsValid(SpawningGroup))
	{
		ActiveSpawningGroups.Add(SpawningGroup);
	}
}

bool UCT_SpawningWorldSubsystem::ValidateSpawningDataAsset(UCT_SpawningDataAsset* SpawningDataAsset)
{
	if (!IsValid(SpawningDataAsset))
	{
		UE_LOG(LogSpawningSubsystem, Warning, TEXT("SpawnDataAsset, named %s, was invalid"), *SpawningDataAsset->SpawningDataName );
		return false;
	}
	if (SpawningDataAsset->TypeToSpawn == ECT_TypeToSpawn::ECT_Max)
	{
		UE_LOG(LogSpawningSubsystem, Warning, TEXT("SpawnDataAsset, named %s, does not have a defined 'Type to Spawn' - the value was left as the default"), *SpawningDataAsset->SpawningDataName );
		return false;
	}
	if (SpawningDataAsset->NPCClass == nullptr && SpawningDataAsset->TypeToSpawn == ECT_TypeToSpawn::NPC)
	{
		UE_LOG(LogSpawningSubsystem, Warning, TEXT("SpawnDataAsset, named %s, is set to spawn an NPC, but NPC Class is invalid"), *SpawningDataAsset->SpawningDataName );
		return false;
	}
	if (SpawningDataAsset->ControllerClass == nullptr && SpawningDataAsset->TypeToSpawn == ECT_TypeToSpawn::NPC)
	{
		UE_LOG(LogSpawningSubsystem, Warning, TEXT("SpawnDataAsset, named %s, is set to spawn an NPC, but the Controller Class is invalid"), *SpawningDataAsset->SpawningDataName );
		return false;
	}
	if (SpawningDataAsset->StateTree == nullptr && SpawningDataAsset->TypeToSpawn == ECT_TypeToSpawn::NPC)
	{
		UE_LOG(LogSpawningSubsystem, Warning, TEXT("SpawnDataAsset, named %s, is set to spawn an NPC, but the State Tree is invalid"), *SpawningDataAsset->SpawningDataName );
		return false;
	}
	if (SpawningDataAsset->ObjectClass == nullptr && SpawningDataAsset->TypeToSpawn == ECT_TypeToSpawn::Object)
	{
		UE_LOG(LogSpawningSubsystem, Warning, TEXT("SpawnDataAsset, named %s, is set to spawn an Object, but the Object Class is invalid"), *SpawningDataAsset->SpawningDataName );
		return false;
	}
	
	return true;
}
