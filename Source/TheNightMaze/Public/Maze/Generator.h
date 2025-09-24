// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Generator.generated.h"

class UMazeRoomDetails;
class AMazeRoom;

UCLASS()
class THENIGHTMAZE_API AGenerator : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AGenerator();
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Maze | Start Room")
	UMazeRoomDetails* RoomDetails = nullptr;
	
	UPROPERTY(BlueprintReadOnly, Category="Maze")
	FRandomStream RandomStream;

	UFUNCTION(BlueprintCallable, Category = "Maze")
	void StartMaze();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="Maze")
	TArray<AMazeRoom*> MazeRooms;

	void CreateRoom(int DoorCount);

	UFUNCTION()
	void OnRoomEntered(AMazeRoom* RoomEntered);
	UFUNCTION()
	void OnRoomExited(AMazeRoom* RoomExited);
	
public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

};
