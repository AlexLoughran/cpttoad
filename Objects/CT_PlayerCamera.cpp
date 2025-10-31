// Fill out your copyright notice in the Description page of Project Settings.

#include "CT_PlayerCamera.h"

#include "CaptainToad/Data/CT_PlayerCameraDataAsset.h"
#include "CaptainToad/Misc/CT_Statics.h"
#include "CaptainToad/Player/CT_CharacterPlayer.h"
#include "CaptainToad/Player/CT_PlayerController.h"
#include "Camera\CameraComponent.h"
#include "CT_CameraAnchor.h"
#include "GameFramework\SpringArmComponent.h"
#include "InputActionValue.h"

ACT_PlayerCamera::ACT_PlayerCamera()
{
	bReplicates = true;
	
	RootComponent = CreateDefaultSubobject<USceneComponent>("Root");
	
	if (IsValid(RootComponent))
	{
		RootComponent->SetMobility(EComponentMobility::Movable);
	}
	
	
	SpringArmComponent = CreateDefaultSubobject<USpringArmComponent>(TEXT("SpringArmComponent"));
	
	if (IsValid(SpringArmComponent))
	{
		SpringArmComponent->SetupAttachment(RootComponent);
		SpringArmComponent->bDoCollisionTest = false;
		SpringArmComponent->TargetArmLength = 1050.f;
		SpringArmComponent->bEnableCameraLag = true;
		SpringArmComponent->CameraLagSpeed = 3.0f;
		SpringArmComponent->CameraLagMaxDistance = 10.f;
	}
	
	CameraComponent = CreateDefaultSubobject<UCameraComponent>("CameraComponent"); 
	CameraComponent->SetupAttachment(SpringArmComponent);
	
	if (IsValid(CameraComponent))
	{
		CameraComponent->bUsePawnControlRotation = false;
	}
}

void ACT_PlayerCamera::BeginPlay()
{
	Super::BeginPlay();
	
	OnPlayerCameraInitiated.Broadcast(this);
}


void ACT_PlayerCamera::Rotate(const FInputActionValue& InputActionValue)
{
	const FVector2D InputAxisVector = InputActionValue.Get<FVector2D>();

	// FYI: The MAX Pitch Rotation Value is the MAX HEIGHT the camera can be rotated to
	// Negative pitch numbers mean the camera is sent higher above the terrain
	// So the MAX value should be a smaller, negative number, than the MIN Pitch Rotation Value

	float NewPitch = this->GetActorRotation().Pitch;
	float NewYaw = this->GetActorRotation().Yaw;
	float NewRoll = this->GetActorRotation().Roll;

	if (ACT_PlayerController* OwnerController = UCT_Statics::GetACTPlayerController(OwnerCharacter))
	{
		if (CurrentPlayerCameraInfo.PlayerCameraDataAsset->bAllowPitchRotation)
		{
			// Remember that PitchRotation_Min is technically Lower Rotation Limit so it'll be a positive value since that means the object is rotated down
			if ((NewPitch + InputAxisVector.Y) < CurrentPlayerCameraInfo.PlayerCameraDataAsset->PitchRotation_Min && (NewPitch + InputAxisVector.Y) > CurrentPlayerCameraInfo.PlayerCameraDataAsset->PitchRotation_Max)
			{
				NewPitch += InputAxisVector.Y;
			}
		}

		if (CurrentPlayerCameraInfo.PlayerCameraDataAsset->bAllowYawRotation)
		{
			if (CurrentPlayerCameraInfo.PlayerCameraDataAsset->bConstrainYawRotation)
			{
				if ((NewYaw + InputAxisVector.X) > CurrentPlayerCameraInfo.PlayerCameraDataAsset->YawRotation_Min && (NewYaw + InputAxisVector.Y) < CurrentPlayerCameraInfo.PlayerCameraDataAsset->YawRotation_Max)
				{
					NewYaw += InputAxisVector.X;
				}
				else if ((NewYaw + InputAxisVector.X) < CurrentPlayerCameraInfo.PlayerCameraDataAsset->YawRotation_Min)
				{
					NewYaw = CurrentPlayerCameraInfo.PlayerCameraDataAsset->YawRotation_Min;
				}
				else if ((NewYaw + InputAxisVector.Y) > CurrentPlayerCameraInfo.PlayerCameraDataAsset->YawRotation_Max)
				{
					NewYaw = CurrentPlayerCameraInfo.PlayerCameraDataAsset->YawRotation_Max;
				}
			
				// Nothing is added if the Yaw Value is outside the limits and being constrained
			}
			else
			{
				NewYaw += InputAxisVector.X;
			}
		}
		
		OwnerController->SetControlRotation(FRotator(0.0f, NewYaw, 0.0f));
		this->SetActorRotation(FRotator(NewPitch, NewYaw, NewRoll));
	}
}

void ACT_PlayerCamera::Move(const FInputActionValue& InputActionValue)
{
	const FVector2D InputAxisVector = InputActionValue.Get<FVector2D>();

	float NewPositionX = this->GetActorLocation().X;
	float NewPositionY = this->GetActorLocation().Y;
	float NewPositionZ = this->GetActorLocation().Z;
	
	FVector RelativePosition = UCT_Statics::MapWorldLocationBetweenVolumes(OwnerCharacter->GetActorLocation(), CurrentPlayerCameraInfo.PlayerMovementVolume, CurrentPlayerCameraInfo.CameraMovementVolume);
	
	if (CurrentPlayerCameraInfo.PlayerCameraDataAsset->bAllowMovement_X)
    {
     	NewPositionX = RelativePosition.X;
    }

	if (CurrentPlayerCameraInfo.PlayerCameraDataAsset->bAllowMovement_Y)
	{
		NewPositionY = RelativePosition.Y;
	}
	if (CurrentPlayerCameraInfo.PlayerCameraDataAsset->bAllowMovement_Z)
	{
		NewPositionZ = RelativePosition.Z;
	}

	this->SetActorLocation(FVector(NewPositionX, NewPositionY, NewPositionZ));
}

void ACT_PlayerCamera::SetPlayerCameraInfoOnCamera(const FCTPlayerCameraInfo& InPlayerCameraInfo)
{
	CurrentPlayerCameraInfo = InPlayerCameraInfo;

	SpringArmComponent->TargetArmLength = CurrentPlayerCameraInfo.PlayerCameraDataAsset->SpringArmLength_Starting;
	this->SetActorRotation(CurrentPlayerCameraInfo.PlayerCameraDataAsset->StartingRotation);
	this->SetActorLocation(CurrentPlayerCameraInfo.CameraAnchor->GetActorLocation());
}




