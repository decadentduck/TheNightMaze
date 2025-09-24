// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "Subsystems/WorldSubsystem.h"
#include "MazeGameSubsystem.generated.h"

class AGenerator;
/**
 * 
 */
UCLASS()
class THENIGHTMAZE_API UMazeGameSubsystem : public UWorldSubsystem
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintPure, Category="Maze", meta = (WorldContext = "WorldContextObject"))
	static AGenerator* GetMazeGenerator(const UObject* WorldContextObject);
	
protected:
	UPROPERTY()
	AGenerator* MazeGenerator;
};
