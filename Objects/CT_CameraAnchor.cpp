// Fill out your copyright notice in the Description page of Project Settings.

#include "CT_CameraAnchor.h"

#include "CaptainToad/Data/CT_DataTypes.h"
#include "CaptainToad/Data/CT_PlayerCameraDataAsset.h"
#include "Components/BillboardComponent.h"
#include "Components/BoxComponent.h"
#include "Components/MaterialBillboardComponent.h"
#include "Engine/Texture2D.h"

DEFINE_LOG_CATEGORY(LogCameraAnchor)

ACT_CameraAnchor::ACT_CameraAnchor(const class FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	bPlayerCameraInfoIsValid = SetPlayerCameraInfoStruct();

#if WITH_EDITOR
	SpriteConstruction(ObjectInitializer);
	BillboardSpriteConstruction(ObjectInitializer);
#endif
}

void ACT_CameraAnchor::GetOwnedGameplayTags(FGameplayTagContainer& TagContainer) const
{
	TagContainer = GameplayTags;
}

void ACT_CameraAnchor::SpriteConstruction(const class FObjectInitializer& ObjectInitializer)
{
	struct FConstructorStatics
	{
		ConstructorHelpers::FObjectFinderOptional<UTexture2D> TextureObject;
		FName SpriteCategory;
		FText SpriteName;

		FConstructorStatics()
			: TextureObject(TEXT("/Engine/EditorResources/EmptyActor"))
			, SpriteCategory(TEXT("TaggedActor"))
			, SpriteName(NSLOCTEXT("Tagged Actor Icon", "Tagged Actor Icon", "Tagged Actor Icon"))
		{
		}
	};
	
	USceneComponent* SceneComponent = ObjectInitializer.CreateDefaultSubobject<USceneComponent>(this, TEXT("SceneComp"));
	RootComponent = SceneComponent;
	RootComponent->Mobility = EComponentMobility::Static;

#if WITH_EDITORONLY_DATA
	SpriteComponent = ObjectInitializer.CreateEditorOnlyDefaultSubobject<UBillboardComponent>(this, TEXT("Sprite"));
	FConstructorStatics ConstructorStatics;
	
	if (SpriteComponent)
	{
		//SpriteComponent->Elements[0].Material = 
		SpriteComponent->Sprite = ConstructorStatics.TextureObject.Get();
		SpriteComponent->SetupAttachment(RootComponent);
		SpriteComponent->bIsScreenSizeScaled = true;
		SpriteComponent->bUseInEditorScaling = true;
		SpriteComponent->EditorScale = 1.0f;
		SpriteComponent->ScreenSize = 0.5f;
		SpriteComponent->SetRelativeScale3D(FVector(0.25f, 0.25f, 0.25f));
		SpriteComponent->SpriteInfo.Category = ConstructorStatics.SpriteCategory;		
		SpriteComponent->SpriteInfo.DisplayName = ConstructorStatics.SpriteName;	
		SpriteComponent->Mobility = EComponentMobility::Static;
	}
#endif
}

void ACT_CameraAnchor::BillboardSpriteConstruction(const class FObjectInitializer& ObjectInitializer)
{
	struct FConstructorStatics
	{
		ConstructorHelpers::FObjectFinderOptional<UTexture2D> TextureObject;
		FName SpriteCategory;
		FText SpriteName;

		FConstructorStatics()
			: TextureObject(TEXT("/Engine/EditorResources/CameraAnchor"))
			, SpriteCategory(TEXT("TaggedActor"))
			, SpriteName(NSLOCTEXT("Tagged Actor Icon", "Tagged Actor Icon", "Tagged Actor Icon"))
		{
		}
	};

#if WITH_EDITORONLY_DATA
	MaterialBillboardComponent = ObjectInitializer.CreateEditorOnlyDefaultSubobject<UMaterialBillboardComponent>(this, TEXT("MaterialSprite"));
	FConstructorStatics ConstructorStatics;
	
	if (MaterialBillboardComponent)
	{
		MaterialBillboardComponent->SetupAttachment(RootComponent);
		MaterialBillboardComponent->SetRelativeScale3D(FVector(0.5f, 0.5f, 0.5f));
		MaterialBillboardComponent->Mobility = EComponentMobility::Static;
	}
#endif
}

FCTPlayerCameraInfo ACT_CameraAnchor::GetPlayerCameraInfoStruct()
{
	return PlayerCameraInfo;
}

bool ACT_CameraAnchor::SetPlayerCameraInfoStruct()
{
	// This is called by the Camera Subsystem
	// Potentially this function should be moved into that class entirely
	
	if (PlayerCameraDataAsset)
	{
		if (PlayerCameraDataAsset->SpringArmLength_Starting < SPRINGARMLENGTH_STARTING_MIN)
		{
			FString TestMsg = FString::Printf(TEXT("SpringArmLength_Starting Value on %s is too short to work properly"),*this->GetName());
			GEngine->AddOnScreenDebugMessage(INDEX_NONE, 60.0f, FColor::Red, TestMsg);

			return false;
		}
		if (PlayerCameraDataAsset->bAllowZoom == true)
		{
			// We only care about the SpringArm Min/Max values if Zoom is enabled
			if (PlayerCameraDataAsset->SpringArmLength_Min > PlayerCameraDataAsset->SpringArmLength_Starting || PlayerCameraDataAsset->SpringArmLength_Max < PlayerCameraDataAsset->SpringArmLength_Starting || PlayerCameraDataAsset->SpringArmLength_Min >= PlayerCameraDataAsset->SpringArmLength_Max)
			{
				FString TestMsg = FString::Printf(TEXT("%s has Zoom Enabled but the SpringArm Values are not set up correctly"),*this->GetName());
				GEngine->AddOnScreenDebugMessage(INDEX_NONE, 60.0f, FColor::Red, TestMsg);

				return false;
			}
		}
		if (PlayerCameraDataAsset->bAllowMovement_X == true || PlayerCameraDataAsset->bAllowMovement_Y == true || PlayerCameraDataAsset->bAllowMovement_Z == true)
		{
			if (CameraMovementVolume == nullptr || PlayerMovementVolume == nullptr)
			{
				FString TestMsg = FString::Printf(TEXT("%s has some Movement Enabled but does not have a valid Camera Movement Volume or Level Movement Volume to constrain movement"),*this->GetName());
				GEngine->AddOnScreenDebugMessage(INDEX_NONE, 60.0f, FColor::Red, TestMsg);

				return false;
			}
			else
			{
				PlayerCameraInfo.CameraMovementVolume = CameraMovementVolume;
				PlayerCameraInfo.PlayerMovementVolume = PlayerMovementVolume;

				if (!FVector(1.0,1.0,1.0).Equals(PlayerCameraInfo.CameraMovementVolume->GetActorScale(), 0.01f))
				{
					FString TestMsg = FString::Printf(TEXT("%s has a Camera Movement Volume that's been scaled - Keep the scale at 1,1,1 or things break"),*this->GetName());
					GEngine->AddOnScreenDebugMessage(INDEX_NONE, 60.0f, FColor::Red, TestMsg);
				}

				if (!FVector(1.0,1.0,1.0).Equals(PlayerCameraInfo.PlayerMovementVolume->GetActorScale(), 0.01f))
				{
					FString TestMsg = FString::Printf(TEXT("%s has a Player Movement Volume that's been scaled - Keep the scale at 1,1,1 or things break"),*this->GetName());
					GEngine->AddOnScreenDebugMessage(INDEX_NONE, 60.0f, FColor::Red, TestMsg);
				}
			}
		}
		if (PlayerCameraDataAsset->bAllowMovement_X == true)
		{
			if (CameraMovementVolume->BoxComponent->GetUnscaledBoxExtent().X < MOVEMENTLENGTH_MIN)
			{
				FString TestMsg = FString::Printf(TEXT("%s has X-Axis Movement Enabled but the Extent in this direction is lower than the min viable value"),*this->GetName());
				GEngine->AddOnScreenDebugMessage(INDEX_NONE, 60.0f, FColor::Red, TestMsg);

				return false;
			}
		}
		if (PlayerCameraDataAsset->bAllowMovement_Y == true)
		{
			if (CameraMovementVolume->BoxComponent->GetUnscaledBoxExtent().Y < MOVEMENTLENGTH_MIN)
			{
				FString TestMsg = FString::Printf(TEXT("%s has Y-Axis Movement Enabled but the Extent in this direction is lower than the min viable value"),*this->GetName());
				GEngine->AddOnScreenDebugMessage(INDEX_NONE, 60.0f, FColor::Red, TestMsg);

				return false;
			}
		}
		if (PlayerCameraDataAsset->bAllowMovement_Z == true)
		{
			if (CameraMovementVolume->BoxComponent->GetUnscaledBoxExtent().Z < MOVEMENTLENGTH_MIN)
			{
				FString TestMsg = FString::Printf(TEXT("%s has Z-Axis Movement Enabled but the Extent in this direction is lower than the min viable value"),*this->GetName());
				GEngine->AddOnScreenDebugMessage(INDEX_NONE, 60.0f, FColor::Red, TestMsg);

				return false;
			}
		}
		if (PlayerCameraDataAsset->bAllowYawRotation == true && PlayerCameraDataAsset->bConstrainYawRotation == true)
		{
			if (PlayerCameraDataAsset->YawRotation_Min >= PlayerCameraDataAsset->YawRotation_Max)
			{
				FString TestMsg = FString::Printf(TEXT("%s is Constraining Yaw Rotation but the Min Value is greater than the Max Value"),*this->GetName());
				GEngine->AddOnScreenDebugMessage(INDEX_NONE, 60.0f, FColor::Red, TestMsg);

				return false;
			}
		}
		if (PlayerCameraDataAsset->bAllowPitchRotation == true)
		{
			// Remember that Pitch Rotation is weird. -90 Pitch is the highest the camera can reach, then the greater the number the lower the camera rotates
			// In our case the MIN value refers to the lowest HEIGHT the camera should be able to rotate to
			if (PlayerCameraDataAsset->PitchRotation_Min <= PlayerCameraDataAsset->PitchRotation_Max)
			{
				FString TestMsg = FString::Printf(TEXT("The Pitch Values on %s have the Min Value less than the Max Value"),*this->GetName());
				GEngine->AddOnScreenDebugMessage(INDEX_NONE, 60.0f, FColor::Red, TestMsg);

				return false;
			}
		}

		PlayerCameraInfo.CameraAnchor = this;
		PlayerCameraInfo.PlayerCameraDataAsset = PlayerCameraDataAsset;

		return true;
	}
	return false;
}



