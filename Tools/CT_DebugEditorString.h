// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Debug/DebugDrawComponent.h"
#include "CT_DebugEditorString.generated.h"


struct FDebugSceneProxyData
{
	struct FDebugText
	{
		FVector Location;
		FString Text;

		FDebugText() {}
		FDebugText(const FVector& InLocation, const FString& InText) : Location(InLocation), Text(InText){}
	};

	TArray<FDebugText> DebugLabels;
};

class FDebugSceneProxy : public FDebugRenderSceneProxy
{
public:
	FDebugSceneProxy(const UPrimitiveComponent* InComponent, FDebugSceneProxyData* ProxyData);

	FDebugSceneProxyData ProxyData;
};

class FDebugTextDelegateHelper : public FDebugDrawDelegateHelper
{
public:
	virtual void DrawDebugLabels(UCanvas* Canvas, APlayerController*) override;

	void SetupFromProxy(const FDebugSceneProxy* InSceneProxy);

	TArray<FDebugSceneProxyData::FDebugText> DebugLabels;

protected:
	FString LinestrHexWith = TEXT("#B45DFFFF");
	FColor TextColor = FColor::FromHex(LinestrHexWith);
	
};

UCLASS()
class CAPTAINTOAD_API UCT_DebugEditorString : public UDebugDrawComponent
{
	GENERATED_BODY()

public:
	UCT_DebugEditorString(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());

	// The FDebugRenderSceneProxy is the struct that contains all the information for creating a debug box, text, or object on screen
	virtual FDebugRenderSceneProxy* CreateDebugSceneProxy() override;
	virtual FDebugDrawDelegateHelper& GetDebugDrawDelegateHelper() override { return DebugDrawDelegateManager; }
	virtual FBoxSphereBounds CalcBounds(const FTransform& LocalToWorld) const override;
	
	FDebugTextDelegateHelper DebugDrawDelegateManager;


};
