// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "MazeRoom.generated.h"

class ATheNightMazeCharacter;
class UBoxComponent;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnRoomUpdated, class AMazeRoom*, MazeRoomUpdated);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnRoomEntered, class AMazeRoom*, MazeRoomEntered);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnRoomExited, class AMazeRoom*, MazeRoomExited);


USTRUCT(BlueprintType)
struct FMazeRoomData
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category="Maze")
	FVector RoomLocation;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Maze")
	FVector RoomSize;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Maze")
	float FloorHeight;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Maze")
	class UMazeRoomDetails* RoomDetails;

	FMazeRoomData(UMazeRoomDetails* Details = nullptr, FVector Location = FVector(), FVector Size = FVector(), float Height = 0.0f)
	{
		RoomDetails = Details;
		RoomLocation = Location;
		RoomSize = Size;
		FloorHeight = Height;
	}
};

USTRUCT(BlueprintType)
struct FMazeRoomDoorWay
{
	GENERATED_BODY()

	FMazeRoomDoorWay();
	FMazeRoomDoorWay(const FBoxSphereBounds& Door_, AMazeRoom* Room_= nullptr): Door(Door_), Room(Room_)  { }
	
	UPROPERTY()
	FBoxSphereBounds Door;
	UPROPERTY()
	AMazeRoom* Room;
};

UCLASS(BlueprintType)
class THENIGHTMAZE_API AMazeRoom : public AActor
{
	GENERATED_BODY()
	
public:	
	AMazeRoom();

	virtual void BeginPlay() override;
	
	UPROPERTY(BlueprintReadWrite, EditDefaultsOnly, Category="Maze")
	UBoxComponent* RoomOverlapBox;

	UPROPERTY(BlueprintReadWrite, EditDefaultsOnly, Category="Maze")
	USceneComponent* RoomRootComp;

	UPROPERTY(BlueprintReadWrite, EditDefaultsOnly, Category="Maze")
	UStaticMeshComponent* RoomFloor;
		
	UPROPERTY(BlueprintReadWrite, EditAnywhere,  Category="Maze")
	TArray<UStaticMeshComponent*> RoomWalls;
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="Maze")
	FMazeRoomData RoomData;

	UPROPERTY()
	TArray<AActor*> ObjectActors;
	
	UPROPERTY()
	TArray<FMazeRoomDoorWay> ConnectedRooms;

	UPROPERTY(BlueprintAssignable)
	FOnRoomUpdated OnRoomUpdated;
	UPROPERTY(BlueprintAssignable)
	FOnRoomEntered OnRoomEntered;
	UPROPERTY(BlueprintAssignable)
	FOnRoomExited OnRoomExited;
	
protected:

	virtual void Destroyed() override;

	void CreateWall(const FVector& Point1, const FVector& Point2, const TArray<FBoxSphereBounds> &Doors = TArray<FBoxSphereBounds>(),
		const FRotator& Rotation = FRotator());
	void CreateWall_Internal(const FVector& Point1, const FVector& Point2, const FRotator& Rotation);

	UFUNCTION()
	void OnRoomOverlapBegin(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
		UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult & SweepResult);
	UFUNCTION()
	void OnRoomOverlapEnd(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
		UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);


public:
	void SetupRoom(const FMazeRoomData& NewRoomData);
	void CreateWalls();
	void CreateFloors() const;
	void GenerateItems();

	static void ResizeMeshToBounds(UStaticMeshComponent* MeshComp, const FVector& Bounds, const FVector& CentreRelative = FVector(0.0f));
	static UStaticMeshComponent* CreateStaticMesh(const FVector& Centre, const FVector& Bounds, UStaticMesh* Mesh, UMaterialInterface* Material, USceneComponent* Parent);
	static UStaticMeshComponent* CreateWallMesh(const FVector& Centre, const FVector& Bounds, const FRotator& Rotation,
		UStaticMesh* Mesh, UMaterialInterface* Material, USceneComponent* Parent);

	void AddDoorWorldSpace(FBoxSphereBounds NewDoor);

	UPROPERTY()
	TArray<ATheNightMazeCharacter*> PlayersInRoom;
};
