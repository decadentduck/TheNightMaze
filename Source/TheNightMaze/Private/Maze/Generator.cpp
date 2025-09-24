// Fill out your copyright notice in the Description page of Project Settings.


#include "Maze/Generator.h"

#include "TheNightMazeCharacter.h"
#include "Components/BoxComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Maze/MazeRoom.h"

// Sets default values
AGenerator::AGenerator()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

void AGenerator::StartMaze()
{
	RandomStream.Initialize(FMath::RandRange(0, 1000000));

	CreateRoom(2);

	TArray<AActor*> FoundActors;
	UGameplayStatics::GetAllActorsOfClass(GetWorld(), ATheNightMazeCharacter::StaticClass(), FoundActors);

	for (AActor* Actor : FoundActors)
		Actor->SetActorLocation(MazeRooms[0]->RoomOverlapBox->GetComponentLocation());
}

// Called when the game starts or when spawned
void AGenerator::BeginPlay()
{
	Super::BeginPlay();

	StartMaze();
}

void AGenerator::CreateRoom(int DoorCount)
{
	AMazeRoom* Room = Cast<AMazeRoom>(UGameplayStatics::BeginDeferredActorSpawnFromClass(this, AMazeRoom::StaticClass(), FTransform()));
	UGameplayStatics::FinishSpawningActor(Room, FTransform());
		
	Room->SetupRoom(RoomDetails);
	Room->OnRoomEntered.AddDynamic(this, &AGenerator::OnRoomEntered);
	MazeRooms.Add(Room);
}

void AGenerator::OnRoomEntered(AMazeRoom* RoomEntered)
{
	
}

void AGenerator::OnRoomExited(AMazeRoom* RoomExited)
{
	
}

// Called every frame
void AGenerator::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

