// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Maze/PlacementScripts/MazeObjectPlacementScript.h"
#include "PlacementScript_FloorRandom.generated.h"

/**
 * 
 */
UCLASS()
class THENIGHTMAZE_API UPlacementScript_FloorRandom : public UMazeObjectPlacementScript
{
	GENERATED_BODY()
	
	virtual TArray<AActor*> PlaceObjectsInRoom_Implementation(AMazeRoom* Room, TSubclassOf<AActor> ActorClass, int Quantity = 1) override;
};
