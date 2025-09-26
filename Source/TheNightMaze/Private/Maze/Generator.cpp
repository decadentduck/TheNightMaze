// Fill out your copyright notice in the Description page of Project Settings.


#include "Maze/Generator.h"

#include "TheNightMazeCharacter.h"
#include "Components/BoxComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Maze/MazeRoom.h"
#include "Maze/MazeRoomDataAsset.h"

// Sets default values
AGenerator::AGenerator()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;

	Root = CreateDefaultSubobject<USceneComponent>("Root");
	SetRootComponent(Root);
}

void AGenerator::StartMaze()
{
	RandomStream.Initialize(Seed);
	CreateRoom(2, GetActorLocation());

}

void AGenerator::MovePlayerToMaze(ATheNightMazeCharacter* Player)
{
	Player->SetActorLocation(MazeRooms[0]->RoomOverlapBox->GetComponentLocation());
}

// Called when the game starts or when spawned
void AGenerator::BeginPlay()
{
	Super::BeginPlay();

	StartMaze();
	
}

AMazeRoom* AGenerator::CreateRoom(int DoorCount, FVector WorldLocation, AMazeRoom* ConnectedRoom)
{
	AMazeRoom* Room = Cast<AMazeRoom>(UGameplayStatics::BeginDeferredActorSpawnFromClass(this,
		AMazeRoom::StaticClass(), FTransform()));
	UGameplayStatics::FinishSpawningActor(Room, FTransform());

	FMazeRoomData RoomData = FMazeRoomData( MazeData.RoomDetails, WorldLocation, MazeData.RoomDetails->RoomSize, WorldLocation.Z);

	Room->SetupRoom(RoomData);
	
	//TODO: Check if location already has a room (multiplayer use case)
	TArray<AActor*> FoundActors;
	Room->RoomOverlapBox->GetOverlappingActors(FoundActors, AMazeRoom::StaticClass());
	for (AActor* Actor : FoundActors)
	{
		if (Actor->GetActorLocation() == WorldLocation)
		{
			Room->Destroy();
			return nullptr;
		}
	}

	//Doorway Placement
	TArray<EDoorDirection> AvailableDirections = {EDoorDirection::North, EDoorDirection::East, EDoorDirection::South, EDoorDirection::West};
	
	if (ConnectedRoom)
	{
		FVector RoomCentre = WorldLocation + MazeData.RoomDetails->RoomSize / 2;
		FVector Dir = ConnectedRoom->GetActorLocation() - WorldLocation;
		EDoorDirection DoorDir;

		if (Dir.Y > 0) DoorDir = EDoorDirection::North;
		else if (Dir.Y < 0) DoorDir = EDoorDirection::South;
		else if (Dir.X < 0) DoorDir = EDoorDirection::East;
		else DoorDir = EDoorDirection::West;
		
		Room->AddDoor(DoorDir, MazeData.DoorSize, ConnectedRoom);
		DoorCount--;
		AvailableDirections.Remove(DoorDir);
		
	}
	for (int i = 0; i < DoorCount; i++)
	{
		EDoorDirection DoorDir = AvailableDirections[RandomStream.RandRange(0, AvailableDirections.Num() - 1)];
		AvailableDirections.Remove(DoorDir);
		Room->AddDoor(DoorDir, MazeData.DoorSize);
	}
		
	Room->OnRoomEntered.AddDynamic(this, &AGenerator::OnRoomEntered);
	Room->OnRoomExited.AddDynamic(this, &AGenerator::OnRoomExited);
	MazeRooms.Add(Room);

		Room->CreateWalls();
	return Room;
}

void AGenerator::OnRoomEntered(AMazeRoom* RoomEntered)
{
	TArray<EDoorDirection> Doors;
	RoomEntered->ConnectedRooms.GetKeys(Doors);

	for (EDoorDirection Door : Doors)
	{
		if (!IsValid(RoomEntered->ConnectedRooms[Door].Room))
		{
			FVector Dir = FVector();

			switch (Door)
			{
				case EDoorDirection::North:
					Dir.Y = 1.0f;
					break;
				case EDoorDirection::East:
					Dir.X = -1.0f;
					break;
				case EDoorDirection::South:
					Dir.Y = -1.0f;
					break;
				case EDoorDirection::West:
					Dir.X = 1.0f;
			}
			
			FVector Location = RoomEntered->GetActorLocation() + (MazeData.RoomDetails->RoomSize * Dir);
			Location.Z = GetActorLocation().Z;
			//Check to make sure there's always the ability to spawn a 3rd room.
			RoomEntered->ConnectedRooms[Door].SetRoom(CreateRoom(
				RandomStream.RandRange(RoomEntered->ConnectedRooms.Num() < 2 ? 2 : 1, 4),
				Location, RoomEntered));
		}
	}
}

void AGenerator::OnRoomExited(AMazeRoom* RoomExited)
{
	TArray<EDoorDirection> Doors;
	RoomExited->ConnectedRooms.GetKeys(Doors);

	for (EDoorDirection Door : Doors)
	{
		if (AMazeRoom* Room = RoomExited->ConnectedRooms[Door].Room)
		{
			//TODO: For multiplayer check for adjacent occupied rooms
			if (Room->PlayersInRoom.Num() == 0 && !Room->IsAConnectedRoomOccupied())
			{
				Room->OnRoomEntered.RemoveDynamic(this, &AGenerator::OnRoomEntered);
				Room->OnRoomExited.RemoveDynamic(this, &AGenerator::OnRoomExited);
				Room->Destroy();
				MazeRooms.Remove(Room);
			}
		}
	}
}
