// Fill out your copyright notice in the Description page of Project Settings.


#include "Maze/PlacementScripts/PlacementScript_WallRandom.h"
#include "Maze/Generator.h"
#include "Maze/MazeRoom.h"
#include "Components/StaticMeshComponent.h"
#include "Maze/MazeRoomDataAsset.h"

TArray<AActor*> UPlacementScript_WallRandom::PlaceObjectsInRoom_Implementation(AMazeRoom* Room, TSubclassOf<AActor> ActorClass,
                                                                               int Quantity)
{
	return PlaceObjectsOnWalls(ActorClass, Quantity, Room, Room->RoomWalls, Room->RoomData.RoomDetails->SurfaceDepth);
}

TArray<AActor*> UPlacementScript_WallRandom::PlaceObjectsOnWalls(TSubclassOf<AActor> ActorClass, int Quantity,
	AActor* Parent, TArray<UStaticMeshComponent*> Walls, float SurfaceDepth)
{
	TArray<AActor*> Objects;
	int WallCount = Walls.Num();
	
	
	if ( WallCount > 0)
	{
		for (int i = 0; i < Quantity; i++)
		{
			//Pick a wall
			UStaticMeshComponent* Wall = Walls[GetGenerator(Parent)->RandomStream.RandRange(0, WallCount - 1)];
		
			//Rotate
			FRotator SpawnRotation = Wall->GetForwardVector().Rotation();
			
			if (AActor* Object = SpawnNewActor(Parent, ActorClass, FVector(), SpawnRotation))
			{
				FVector Origin;
				FVector ObjectBounds;

				Object->GetActorBounds(false, Origin, ObjectBounds);
				
				FVector SpawnLocation = RandomSpotOnWall(Wall, ObjectBounds);
				SpawnLocation +=  Wall->GetForwardVector() * (SurfaceDepth / 2.0f);
				Object->SetActorLocation(SpawnLocation);
				Objects.Add(Object);
			}
		}
	
	}
	return Objects;
}

FVector UPlacementScript_WallRandom::RandomSpotOnWall(UStaticMeshComponent* Wall, FVector ObjectBounds)
{
	//Pick a location
	FVector WallHalfBounds = Wall->Bounds.BoxExtent;
	FVector WallOrigin = Wall->Bounds.Origin;

	return FVector(
		Wall->GetComponentLocation().X,
		GetGenerator(Wall)->RandomStream.RandRange(
			WallOrigin.Y - WallHalfBounds.Y + ObjectBounds.Y,
			WallOrigin.Y + WallHalfBounds.Y - ObjectBounds.Y),
		GetGenerator(Wall)->RandomStream.RandRange(
			WallOrigin.Z - WallHalfBounds.Z + ObjectBounds.Z,
			WallOrigin.Z + WallHalfBounds.Z) - ObjectBounds.Z);
}
