// Fill out your copyright notice in the Description page of Project Settings.


#include "CT_CameraWorldSubsystem.h"

#include "CaptainToad/Misc/CT_Statics.h"
#include "CaptainToad/Objects/CT_CameraAnchor.h"
#include "CaptainToad/Objects/CT_PlayerCamera.h"
#include "CaptainToad/Player/CT_CharacterPlayer.h"
#include "Components/BoxComponent.h"
#include "Kismet/GameplayStatics.h"

DEFINE_LOG_CATEGORY(LogACT_CameraSubsystem);


bool UCT_CameraWorldSubsystem::ValidateAndPopulateCameraAnchorSet()
{
	// Calling this from the InitGame function in GameMode
	// Meant to set up Camera Anchors at the start of a level and ensure they have valid data

	CameraAnchorSet.Empty();

	ACT_CameraAnchor* TempDefault = nullptr;
	FGameplayTag DefaultCameraAnchorTag = FGameplayTag::RequestGameplayTag(FName("Level.CameraAnchor.DefaultAnchor"));
	
	TArray<AActor*> FoundActors;
	UGameplayStatics::GetAllActorsOfClass(GetWorld(), ACT_CameraAnchor::StaticClass(), FoundActors);

	if (FoundActors.Num() > 0)
	{
		for (AActor* Actor : FoundActors)
		{
			if (ACT_CameraAnchor* Anchor = Cast<ACT_CameraAnchor>(Actor))
			{
				if (Anchor->SetPlayerCameraInfoStruct())
				{
					Anchor->bPlayerCameraInfoIsValid = true;

					FGameplayTagContainer ActorTags;
					Cast<IGameplayTagAssetInterface>(Anchor)->GetOwnedGameplayTags(ActorTags);
					
					if (ActorTags.HasTagExact(DefaultCameraAnchorTag))
					{
						if (TempDefault != nullptr)
						{
							UE_LOG(LogACT_CameraSubsystem, Error, TEXT("This level has two 'Default' Camera Anchors, which isn't supported. One will be ignored."));
							continue;
						}
						
						TempDefault = Anchor;
					}

					CameraAnchorSet.Add(Anchor);

					// If the anchor is rotated out of Yaw = 0, the character moves in diagonals relative to the camera's position
					Anchor->SetActorRotation(FRotator(0, 0, 0));
				}
			}
		}
	}
	else
	{
		if (GetWorld())
		{
			UE_LOG(LogACT_CameraSubsystem, Error, TEXT("Level %s has no Camera Anchors"), *GetWorld()->GetName());
			return false;
		}
		
		UE_LOG(LogACT_CameraSubsystem, Error, TEXT("A Level tried to load, but had no Camera Anchors"));
		return false;
	}

	if (TempDefault != nullptr)
	{
		DefaultCameraAnchor = TempDefault;
	}
	else
	{
		if (GetWorld())
		{
			UE_LOG(LogACT_CameraSubsystem, Error, TEXT("Level %s has no Default Camera Anchor"), *GetWorld()->GetName());
			return false;
		}
		
		UE_LOG(LogACT_CameraSubsystem, Error, TEXT("A Level tried to load, but had no Default Camera Anchor"));
		return false;
	}

	return true;
}

void UCT_CameraWorldSubsystem::BindToTriggerVolumeDelegates()
{
	if (CameraAnchorSet.Num() > 0)
	{
		for (ACT_CameraAnchor* Anchor : CameraAnchorSet)
		{
			if (Anchor->TriggerSwitchVolume != nullptr)
			{
				Anchor->TriggerSwitchVolume->BoxComponent->OnComponentBeginOverlap.AddDynamic(this, &UCT_CameraWorldSubsystem::ReceiveOverlapNoticeFromAnchorTriggerVolume);
			}
		}
	}
}

void UCT_CameraWorldSubsystem::ReceiveOverlapNoticeFromAnchorTriggerVolume(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
	bool bFromSweep, const FHitResult& SweepResult)
{

	ACT_CameraMovementVolume* OverlappedVolume = Cast<ACT_CameraMovementVolume>(OverlappedComponent->GetOwner());
	ACT_CharacterPlayer* TargetPlayerCharacter = Cast<ACT_CharacterPlayer>(OtherActor);

	
	
	if (OverlappedVolume && TargetPlayerCharacter)
	{
		if (CameraAnchorSet.Num() > 0)
		{
			for (ACT_CameraAnchor* Anchor : CameraAnchorSet)
			{
				if (Anchor->TriggerSwitchVolume == OverlappedVolume && Anchor != TargetPlayerCharacter->PlayerCameraActor->CurrentPlayerCameraInfo.CameraAnchor)
				{
					FString LoughranTestMsg = FString::Printf(TEXT("Character %s, is overlapping %s"), *TargetPlayerCharacter->GetName(), *Anchor->TriggerSwitchVolume->GetName());
					GEngine->AddOnScreenDebugMessage(INDEX_NONE, 60.0f, FColor::Red, LoughranTestMsg);
					
					TargetPlayerCharacter->PlayerCameraActor->SetPlayerCameraInfoOnCamera(Anchor->GetPlayerCameraInfoStruct());
				}
			}
		}
	}
}

ACT_PlayerCamera* UCT_CameraWorldSubsystem::SpawnDefaultPlayerCamera(ACT_PlayerController* OwningController)
{
	if (IsValid(DefaultCameraAnchor))
	{
		ACT_PlayerCamera* DefaultPlayerCamera = GetWorld()->SpawnActor<ACT_PlayerCamera>(ACT_PlayerCamera::StaticClass(), DefaultCameraAnchor->GetActorLocation(), DefaultCameraAnchor->GetActorRotation());
		if (IsValid(DefaultPlayerCamera))
		{
			SetPlayerCameraDataFromTargetAnchor(DefaultPlayerCamera, DefaultCameraAnchor);
			return DefaultPlayerCamera;
		}
	}

	return nullptr;
}

bool UCT_CameraWorldSubsystem::SetPlayerCameraDataFromTargetAnchor(ACT_PlayerCamera*& InPlayerCamera, ACT_CameraAnchor*& InNewCameraAnchor)
{

	if (IsValid(InNewCameraAnchor) && InNewCameraAnchor->bPlayerCameraInfoIsValid && IsValid(InPlayerCamera))
	{
		FCTPlayerCameraInfo TempInfo = InNewCameraAnchor->GetPlayerCameraInfoStruct();
		InPlayerCamera->SetPlayerCameraInfoOnCamera(TempInfo);
	}
	UE_LOG(LogACT_CameraSubsystem, Error, TEXT("A Player Camera was unable to be configured due to a Camera Anchor being null"));
	return false;
}

ACT_CameraAnchor* UCT_CameraWorldSubsystem::GetDefaultCameraAnchor()
{
	return DefaultCameraAnchor;
}

