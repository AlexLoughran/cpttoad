// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CaptainToad/Data/CT_DataTypes.h"
#include "CoreMinimal.h"
#include "CT_CameraMovementVolume.h"
#include "GameFramework/Actor.h"
#include "GameplayTagAssetInterface.h"
#include "GameplayTagContainer.h"

#include "CT_CameraAnchor.generated.h"


class UCT_PlayerCameraDataAsset;
class UMaterialBillboardComponent;
struct FCTPlayerCameraInfo;

DECLARE_LOG_CATEGORY_EXTERN(LogCameraAnchor, Error, All);

UCLASS()
class CAPTAINTOAD_API ACT_CameraAnchor : public AActor, public IGameplayTagAssetInterface
{
	GENERATED_BODY()
	
public:
	// Functions ----------------------------------------------------------------------------------///
	ACT_CameraAnchor(const class FObjectInitializer& ObjectInitializer);
	void SpriteConstruction(const class FObjectInitializer& ObjectInitializer);
	void BillboardSpriteConstruction(const class FObjectInitializer& ObjectInitializer);
	bool SetPlayerCameraInfoStruct();
	
	UFUNCTION(BlueprintCallable)
	virtual void GetOwnedGameplayTags(FGameplayTagContainer& TagContainer) const override;

	UFUNCTION(BlueprintCallable)
	FCTPlayerCameraInfo GetPlayerCameraInfoStruct();

	// Properties ---------------------------------------------------------------------------------///
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Anchor Settings")
	FGameplayTagContainer GameplayTags;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Anchor Settings")
	TObjectPtr<UCT_PlayerCameraDataAsset> PlayerCameraDataAsset;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Anchor Settings", meta=(ToolTip="Volume that defines where the player is expected to move when using this camera - Single Volume can be used for multiple anchors"))
	TObjectPtr<ACT_CameraMovementVolume> PlayerMovementVolume;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Anchor Settings", meta=(ToolTip="Volume that defines the area of the map where the camera can move - Should be unique for each anchor"))
	TObjectPtr<ACT_CameraMovementVolume> CameraMovementVolume;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Anchor Settings", meta=(ToolTip="Volume that triggers the switch to this Camera"))
	TObjectPtr<ACT_CameraMovementVolume> TriggerSwitchVolume;
	
	UPROPERTY(BlueprintReadOnly)
	bool bPlayerCameraInfoIsValid = false;
	
	UPROPERTY(BlueprintReadOnly)
	FCTPlayerCameraInfo PlayerCameraInfo;

	UPROPERTY(BlueprintReadOnly)
	bool bAnchorHasValidPlayerCameraInfo;

protected:
	// Functions ----------------------------------------------------------------------------------///

	
	// Properties ---------------------------------------------------------------------------------///
	UPROPERTY(EditDefaultsOnly)
	TObjectPtr<UBillboardComponent> SpriteComponent;

	UPROPERTY(EditDefaultsOnly)
	TObjectPtr<UMaterialBillboardComponent> MaterialBillboardComponent;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Anchor Settings")
	float SPRINGARMLENGTH_STARTING_MIN = 50.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Anchor Settings")
	float MOVEMENTLENGTH_MIN = 50.0f;
};
