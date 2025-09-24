// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "MazeObjectPlacementScript.generated.h"

class AGenerator;
class AMazeHallway;
class AMazeRoom;
class AActor;

/**
 * 
 */
UCLASS(Blueprintable, BlueprintType)
class THENIGHTMAZE_API UMazeObjectPlacementScript : public UObject
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "MazeObjectPlacementScript")
	TArray<AActor*> PlaceObjectsInRoom(AMazeRoom* Room, TSubclassOf<AActor> ActorClass, int Quantity = 1);
	virtual TArray<AActor*> PlaceObjectsInRoom_Implementation(AMazeRoom* Room, TSubclassOf<AActor> ActorClass, int Quantity = 1);
	
	UFUNCTION(BlueprintCallable, Category = "MazeObjectPlacementScript")
	AActor* SpawnNewActor(AActor* Owner, TSubclassOf<AActor> ActorClass, FVector Location = FVector(0.0f), FRotator Rotation = FRotator::ZeroRotator);

	
	UFUNCTION(BlueprintCallable, Category = "MazeObjectPlacementScript")
	AGenerator* GetGenerator(UObject* WorldContextObject);

	UPROPERTY()
	AGenerator* Generator;
};
