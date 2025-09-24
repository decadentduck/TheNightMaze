// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "PlacementScript_WallRandom.h"
#include "PlacementScript_WallFixedHeight.generated.h"

/**
 * 
 */
UCLASS()
class THENIGHTMAZE_API UPlacementScript_WallFixedHeight : public UPlacementScript_WallRandom
{
	GENERATED_BODY()
	
public:

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "PlacementScript")
	float Height = 100.0f;
	
	virtual FVector RandomSpotOnWall(UStaticMeshComponent* Wall, FVector ObjectBounds) override;

};
