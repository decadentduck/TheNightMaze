// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Generator.generated.h"

class ATheNightMazeCharacter;
class UMazeRoomDetails;
class AMazeRoom;

USTRUCT(BlueprintType)
struct FMazeData
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Maze")
	FVector DoorSize = FVector(300.0f, 300.0f, 500.0f);
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Maze | Start Room")
	UMazeRoomDetails* RoomDetails = nullptr;

};

UCLASS(BlueprintType)
class THENIGHTMAZE_API AGenerator : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AGenerator();

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category="Maze")
	USceneComponent* Root;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Maze")
	FMazeData MazeData;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Maze")
	float Seed;
	
	UPROPERTY(BlueprintReadOnly, Category="Maze")
	FRandomStream RandomStream;

	UFUNCTION(BlueprintCallable, Category = "Maze")
	void StartMaze();

	UFUNCTION(BlueprintCallable, Category = "Maze")
	void MovePlayerToMaze(ATheNightMazeCharacter* Player);
	
protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="Maze")
	TArray<AMazeRoom*> MazeRooms;

	AMazeRoom* CreateRoom(int DoorCount, FVector WorldLocation, AMazeRoom* ConnectedRoom = nullptr);

	UFUNCTION()
	void OnRoomEntered(AMazeRoom* RoomEntered);
	UFUNCTION()
	void OnRoomExited(AMazeRoom* RoomExited);

};
