// Fill out your copyright notice in the Description page of Project Settings.


#include "Maze/MazeGameSubsystem.h"
#include "Engine/World.h"
#include "Maze/Generator.h"

AGenerator* UMazeGameSubsystem::GetMazeGenerator(const UObject* WorldContextObject)
{
	const UWorld* World = WorldContextObject->GetWorld();
	UMazeGameSubsystem* MazeSystem = World->GetSubsystem<UMazeGameSubsystem>();
	if(!MazeSystem) return nullptr;
	
	if(!MazeSystem->MazeGenerator) MazeSystem->MazeGenerator = NewObject<AGenerator>();

	return MazeSystem->MazeGenerator;
}
