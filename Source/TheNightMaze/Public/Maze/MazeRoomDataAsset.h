// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "MazeRoomDataAsset.generated.h"

class UMazeObjectPlacementScript;

USTRUCT(BlueprintType)
struct FMazeRoomObject
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="Maze")
	TSubclassOf<AActor> ObjectClass;
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="Maze")
	TSubclassOf<UMazeObjectPlacementScript> PlacementScript;
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="Maze")
	int Quantity = 1;
};

USTRUCT(BlueprintType)
struct FMazeMesh
{
	GENERATED_BODY()
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="Maze")
	class UStaticMesh* StaticMesh = nullptr;
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="Maze")
	class UMaterialInterface* Material = nullptr;
};

/**
 * 
 */
UCLASS(Blueprintable)
class THENIGHTMAZE_API UMazeRoomDataAsset : public UDataAsset
{
	GENERATED_BODY()

public:
	/**
	 * Assumes pivot Point is at the top of the mesh
	 */
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="Maze")
	FMazeMesh Floor;
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="Maze")
	FMazeMesh Wall;
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="Maze")
	float SurfaceDepth = 5.0f;

	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="Maze")
	TArray<FMazeRoomObject> Objects;
	
};

/**
 * 
 */
UCLASS(Blueprintable)
class THENIGHTMAZE_API UMazeRoomDetails : public UMazeRoomDataAsset
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta=(EditCondition = "ConstantSize == true"), Category="Maze")
	FVector RoomSize = FVector(700.0f, 700.0f, 500.0f);
};
