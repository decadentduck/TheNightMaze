// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Maze/PlacementScripts/MazeObjectPlacementScript.h"
#include "PlacementScript_WallRandom.generated.h"

/**
 * 
 */
UCLASS()
class THENIGHTMAZE_API UPlacementScript_WallRandom : public UMazeObjectPlacementScript
{
	GENERATED_BODY()
	
	virtual TArray<AActor*> PlaceObjectsInRoom_Implementation(AMazeRoom* Room, TSubclassOf<AActor> ActorClass, int Quantity = 1) override;
	
	TArray<AActor*> PlaceObjectsOnWalls(TSubclassOf<AActor> ActorClass, int Quantity, AActor* Parent, TArray<UStaticMeshComponent*> Walls, float SurfaceDepth);
	virtual FVector RandomSpotOnWall(UStaticMeshComponent* Wall, FVector ObjectBounds);
};
