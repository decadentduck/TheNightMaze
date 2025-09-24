// Fill out your copyright notice in the Description page of Project Settings.


#include "Maze/PlacementScripts/MazeObjectPlacementScript.h"

#include "Maze/MazeGameSubsystem.h"
#include "Maze/Generator.h"
#include "Maze/MazeRoom.h"
#include "Engine/World.h"



TArray<AActor*> UMazeObjectPlacementScript::PlaceObjectsInRoom_Implementation(AMazeRoom* Room, const TSubclassOf<AActor> ActorClass, const int Quantity)
{
	TArray<AActor*> Objects;

	for (int i = 0; i < Quantity; i++)
	{
		Objects.Add(SpawnNewActor(Room, ActorClass));
	}
	
	return Objects;
}

AActor* UMazeObjectPlacementScript::SpawnNewActor(AActor* Owner, TSubclassOf<AActor> ActorClass, FVector Location,
	FRotator Rotation)
{
	FActorSpawnParameters SpawnParameters;
	SpawnParameters.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;
	SpawnParameters.Owner = Owner;
	AActor* NewActor = Owner->GetWorld()->SpawnActor<AActor>(ActorClass, Location, Rotation, SpawnParameters);

	NewActor->AttachToActor(Owner, FAttachmentTransformRules::KeepWorldTransform);
	return NewActor;
}

AGenerator* UMazeObjectPlacementScript::GetGenerator(UObject* WorldContextObject)
{
	if(Generator) return Generator;

	const UMazeGameSubsystem* GameInstance = WorldContextObject->GetWorld()->GetSubsystem<UMazeGameSubsystem>();

	if (!GameInstance) return nullptr;
	
	return GameInstance->GetMazeGenerator(WorldContextObject);
}
