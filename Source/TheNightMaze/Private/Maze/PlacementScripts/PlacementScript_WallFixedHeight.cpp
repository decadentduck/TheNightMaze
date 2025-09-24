// Fill out your copyright notice in the Description page of Project Settings.


#include "Maze/PlacementScripts/PlacementScript_WallFixedHeight.h"
#include "GameFramework/Actor.h"
#include "Components/StaticMeshComponent.h"
#include "Maze/Generator.h"

FVector UPlacementScript_WallFixedHeight::RandomSpotOnWall(UStaticMeshComponent* Wall, FVector ObjectBounds)
{
	//Pick a location
	FVector WallHalfBounds = Wall->Bounds.BoxExtent;
	FVector WallOrigin = Wall->Bounds.Origin;
			
	return FVector(
		Wall->GetComponentLocation().X,
		GetGenerator(Wall)->RandomStream.RandRange(
			WallOrigin.Y - WallHalfBounds.Y,
			WallOrigin.Y + WallHalfBounds.Y),
		Height);
}
