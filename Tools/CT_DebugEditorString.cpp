// Fill out your copyright notice in the Description page of Project Settings.


#include "CT_DebugEditorString.h"

#include "CaptainToad/Objects/Patrols/CT_PatrolNode.h"
#include "Engine/Canvas.h"

FDebugSceneProxy::FDebugSceneProxy(const UPrimitiveComponent* InComponent, FDebugSceneProxyData* ProxyData)
 : FDebugRenderSceneProxy(InComponent)
{
	DrawType = EDrawType::SolidAndWireMeshes;
	ViewFlagName = TEXT("DebugEditorLabels");

	this->ProxyData = *ProxyData;

	for(const auto& Text : ProxyData->DebugLabels)
	{
		this->Texts.Add({
			Text.Text,
			Text.Location,
			FColor::White
		});
	}
}

void FDebugTextDelegateHelper::DrawDebugLabels(UCanvas* Canvas, APlayerController* PlayerController)
{
	if(!Canvas) return;

	const FColor OldDrawColor = Canvas->DrawColor;
	Canvas->SetDrawColor(FColor::White);
	const FSceneView* View = Canvas->SceneView;
	const UFont* Font = GEngine->GetSmallFont();
	const FDebugSceneProxyData::FDebugText* DebugText = DebugLabels.GetData();

	for(int32 i = 0; i < DebugLabels.Num(); ++i, ++DebugText)
	{
		if(View->ViewFrustum.IntersectSphere(DebugText->Location, 1.0f))
		{
			const FVector ScreenLoc = Canvas->Project(DebugText->Location);
			const float SizeX = Canvas->UnsafeSizeX;
			const float SizeY = Canvas->UnsafeSizeY;
			Canvas->DrawText(Font, DebugText->Text, ScreenLoc.X - (SizeX * 0.01), ScreenLoc.Y + (SizeY * 0.012), 1.0f, 1.0f);
		}
	}

	Canvas->SetDrawColor(OldDrawColor);
}

void FDebugTextDelegateHelper::SetupFromProxy(const FDebugSceneProxy* InSceneProxy)
{
	DebugLabels.Reset();
	DebugLabels.Append(InSceneProxy->ProxyData.DebugLabels);
} 

UCT_DebugEditorString::UCT_DebugEditorString(const FObjectInitializer& ObjectInitializer) : Super(ObjectInitializer)
{
	FEngineShowFlags::RegisterCustomShowFlag(TEXT("DebugEditorLabels"), false, SFG_Normal,
		FText::FromString("Debug Editor Labels"));
}

FDebugRenderSceneProxy* UCT_DebugEditorString::CreateDebugSceneProxy()
{
	FDebugSceneProxyData ProxyData;

	//Instead of creating a version of this component for each use case, I'll use this code block to check for different owners
	if (ACT_PatrolNode* PatrolNode = Cast<ACT_PatrolNode>(GetOwner()))
	{
		FVector TextPosition = FVector(GetOwner()->GetActorLocation().X, GetOwner()->GetActorLocation().Y, GetOwner()->GetActorLocation().Z - 10.0f);
		ProxyData.DebugLabels.Add({TextPosition, UEnum::GetDisplayValueAsText(PatrolNode->PatrolNodeTask.Task).ToString() });
	}
	else
	{
		ProxyData.DebugLabels.Add({ GetOwner()->GetActorLocation(),TEXT("Unknown Owner")});
	}
	
	FDebugSceneProxy* DebugSceneProxy = new FDebugSceneProxy(this, &ProxyData);
	DebugDrawDelegateManager.SetupFromProxy(DebugSceneProxy);

	return DebugSceneProxy;
}

FBoxSphereBounds UCT_DebugEditorString::CalcBounds(const FTransform& LocalToWorld) const
{
	return FBoxSphereBounds(FBox(FVector(-1000, -1000, -1000), FVector(1000, 1000, 1000)));
}

