// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CaptainToad/Objects/Patrols/CT_PatrolRoute.h"
#include "Components/ActorComponent.h"
#include "EnvironmentQuery/EnvQueryManager.h"
#include "CT_PatrolComponent.generated.h"

class ACT_PatrolRoute;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnPatrolRouteSearchFinished, bool, bSearchWasSuccessful);

UCLASS(Blueprintable)
class CAPTAINTOAD_API UCT_PatrolComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	// Functions --------------------------------------------------------------------------------------------------///
	UCT_PatrolComponent(const class FObjectInitializer& ObjectInitializer);
	void ExitPatrolRoute();
	
	UFUNCTION(BlueprintCallable)
	void UpdatePatrolRouteStatus();

	UFUNCTION(BlueprintNativeEvent, BlueprintCallable)
	void AfterPossession();
	
	UFUNCTION(BlueprintCallable)
	void NewPatrolRouteSearch();
	
	UFUNCTION(BlueprintCallable)
	bool ShouldReturnToPreviousPatrolRoute();

	UFUNCTION(BlueprintCallable)
	bool GetNPCTaskDefinition(int NodeIndex, FCTPatrolNodeNPCTaskDefinition& NPCTaskDefinition);

	UFUNCTION(BlueprintCallable)
	int CalculateNextNodeIndex();
	
	// Properties --------------------------------------------------------------------------------------------------///

	UPROPERTY()
	FOnPatrolRouteSearchFinished OnPatrolRouteSearchFinishedDelegate;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Route Search")
	TObjectPtr<UEnvQuery> GetNearestPatrolQuery;

	UPROPERTY(EditAnywhere, Category = "Route Search", meta = (Units = "Centimeters", ClampMin = "0", UIMin = "0", Description = "Search Radius when looking for a new Patrol Route to use"))
	float NewPatrolSearchRadius  = 2000.0f;

	UPROPERTY(EditAnywhere, Category = "Route Search", meta = (Units = "Centimeters", ClampMin = "0", UIMin = "0", Description = "Search Radius when looking to Return to an already used Patrol Route"))
	float ReturnToPatrolSearchRadius = 1500.0f;
	
	UPROPERTY(BlueprintReadWrite)
	TObjectPtr<ACT_PatrolRoute> CurrentPatrolRoute;

	UPROPERTY(BlueprintReadWrite)
	TObjectPtr<ACT_PatrolRoute> PreviousPatrolRoute;
	
	UPROPERTY(BlueprintReadWrite)
	int CurrentNodeIndex = -1;

	UPROPERTY(BlueprintReadWrite)
	int PreviousNodeIndex = -1;
	
	UPROPERTY(BlueprintReadOnly)
	bool bPatrolExistsWithinRange = false;

	UPROPERTY(BlueprintReadOnly)
	bool bSearchIsComplete = false;

	// Set by the Spawner Object, acts as an easy way to turn Patrolling off for certain characters 
	bool bNPCShouldPatrol = false;
	
	
protected:
	// Functions --------------------------------------------------------------------------------------------------///
	virtual void BeginPlay() override;
	FEnvQueryRequest PatrolRouteRequest;
	void SearchResults(TSharedPtr<FEnvQueryResult> EQSResult);

	// Properties --------------------------------------------------------------------------------------------------///
};
