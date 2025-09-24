// Fill out your copyright notice in the Description page of Project Settings.


#include "Maze/PlacementScripts/PlacementScript_FloorRandom.h"

#include "Maze/Generator.h"
#include "Components/StaticMeshComponent.h"
#include "Maze/MazeRoom.h"
#include "Maze/MazeRoomDataAsset.h"

TArray<AActor*> UPlacementScript_FloorRandom::PlaceObjectsInRoom_Implementation(AMazeRoom* Room,
	TSubclassOf<AActor> ActorClass, int Quantity)
{
	TArray<AActor*> Objects;
	
	FVector RoomLocation = Room->GetActorLocation();
	FVector RoomSize = Room->RoomData.RoomSize;
	
	for (int i = 0; i < Quantity; i++)
	{
		FVector SpawnLocation = FVector(GetGenerator(Room)->RandomStream.RandRange(RoomLocation.X, RoomLocation.X + RoomSize.X),
			GetGenerator(Room)->RandomStream.RandRange(RoomLocation.Y, RoomLocation.Y + RoomSize.Y), RoomLocation.Z);
		FRotator SpawnRotation = FRotator(0, GetGenerator(Room)->RandomStream.RandRange(0, 359), 0);
		
		if (AActor* Object = SpawnNewActor(Room, ActorClass, SpawnLocation, SpawnRotation))
		{
			Objects.Add(Object);
		}
	}
	
	return Objects;
}
