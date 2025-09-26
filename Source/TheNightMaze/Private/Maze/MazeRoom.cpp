// Fill out your copyright notice in the Description page of Project Settings.


#include "Maze/MazeRoom.h"

#include "TheNightMazeCharacter.h"
#include "Maze/MazeRoomDataAsset.h"
#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Kismet/KismetMathLibrary.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Maze/PlacementScripts/MazeObjectPlacementScript.h"

// Sets default values
AMazeRoom::AMazeRoom()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	RoomRootComp = CreateDefaultSubobject<USceneComponent>(TEXT("RoomRootComp"));
	SetRootComponent(RoomRootComp);
	
	RoomOverlapBox = CreateDefaultSubobject<UBoxComponent>(TEXT("BoxComp"));
	RoomOverlapBox->SetupAttachment(GetRootComponent());

	RoomFloor = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("RoomFloor"));
	RoomFloor->SetupAttachment(GetRootComponent());
	RoomFloor->SetCollisionResponseToAllChannels(ECR_Block);
	RoomFloor->SetCollisionObjectType(ECC_WorldStatic);
	RoomFloor->SetGenerateOverlapEvents(false);

}

void AMazeRoom::BeginPlay()
{
	Super::BeginPlay();

	RoomOverlapBox->OnComponentBeginOverlap.AddDynamic(this, &AMazeRoom::OnRoomOverlapBegin);
	RoomOverlapBox->OnComponentEndOverlap.AddDynamic(this, &AMazeRoom::OnRoomOverlapEnd);
}

void AMazeRoom::CreateWalls()
{
	const float North = RoomData.RoomSize.Y;
	const float South = 0;
	const float West = 0;
	const float East = RoomData.RoomSize.X;
	const float Height = RoomData.FloorHeight;
	
	CreateWall(FVector(West, North, Height), FVector(East, North, Height),
		ConnectedRooms.Contains(EDoorDirection::North)? ConnectedRooms[EDoorDirection::North].DoorSize : FVector(),
		FRotator(0.0f, 270.0f, 0.0f));
	CreateWall(FVector(West, South, Height), FVector(East, South, Height),
		ConnectedRooms.Contains(EDoorDirection::South)? ConnectedRooms[EDoorDirection::South].DoorSize : FVector(),
		FRotator(0.0f, 90.0f, 0.0f));
	CreateWall(FVector(West, North, Height), FVector(West, South, Height),
		ConnectedRooms.Contains(EDoorDirection::East)? ConnectedRooms[EDoorDirection::East].DoorSize : FVector(),
		FRotator(0.0f, 0.0f, 0.0f));
	CreateWall(FVector(East, North, Height), FVector(East, South, Height),
		ConnectedRooms.Contains(EDoorDirection::West)? ConnectedRooms[EDoorDirection::West].DoorSize : FVector(),
		FRotator(0.0f, 180.0f, 0.0f));
}

void AMazeRoom::CreateFloors() const
{		
	FVector Offset = RoomData.RoomSize / 2.0f;
	RoomOverlapBox->SetRelativeLocation(Offset);

	//Setup Floor
	RoomFloor->SetStaticMesh(RoomData.RoomDetails->Floor.StaticMesh);
	RoomFloor->SetMaterial(0, RoomData.RoomDetails->Floor.Material);

	const float FloorDepth = RoomData.RoomDetails->SurfaceDepth;
	ResizeMeshToBounds(RoomFloor, FVector(RoomData.RoomSize.X, RoomData.RoomSize.Y, FloorDepth),
		FVector(Offset.X, Offset.Y, -FloorDepth / 2.0f));
	
}

void AMazeRoom::GenerateItems()
{
	for (const FMazeRoomObject Object : RoomData.RoomDetails->Objects)
	{
		UMazeObjectPlacementScript* PlacementScript = Cast<UMazeObjectPlacementScript>(Object.PlacementScript->GetDefaultObject());
		ObjectActors.Append(PlacementScript->PlaceObjectsInRoom(this, Object.ObjectClass, Object.Quantity));
	}
}

void AMazeRoom::Destroyed()
{
	while (ObjectActors.Num() > 0)
	{
		if (AActor* Object = ObjectActors[0])
			Object->Destroy();
		ObjectActors.RemoveAt(0);
	}
	Super::Destroyed();
}

void AMazeRoom::CreateWall(const FVector& Point1, const FVector& Point2, const FVector& Door, const FRotator& Rotation)
{
	if(Door.Size() == 0)
	{
		CreateWall_Internal(Point1, Point2, Rotation);
	}
	else
	{
		FVector A = Point1;

		FVector WallHalfLength = (Point2 - Point1) / 2; 
		FVector Direction = WallHalfLength.GetSafeNormal();
		
		FVector DoorLength = Door * Direction;
		FVector B = A + WallHalfLength - DoorLength / 2;
		B.Z = A.Z;
		CreateWall_Internal(A, B, Rotation);
			
		FVector GapBounds = FVector(
			RoomData.RoomDetails->SurfaceDepth,
			DoorLength.X == 0.0f? DoorLength.Y : DoorLength.X,
			RoomData.RoomSize.Z - Door.Z);
			
		FVector GapCentre = B + DoorLength / 2;
		GapCentre.Z = Door.Z + GapBounds.Z / 2;

		if (!UKismetMathLibrary::NearlyEqual_FloatFloat(GapBounds.Z, 0, 1))
		{
			RoomWalls.Add(CreateWallMesh( GapCentre, GapBounds, Rotation, RoomData.RoomDetails->Wall.StaticMesh,
				RoomData.RoomDetails->Wall.Material, GetRootComponent()));
		}
			
		A = B + DoorLength;

		CreateWall_Internal(A, Point2, Rotation);
	}
}

void AMazeRoom::CreateWall_Internal(const FVector& Point1, const FVector& Point2, const FRotator& Rotation)
{
	const FVector Bounds = FVector(RoomData.RoomDetails->SurfaceDepth, FVector::Distance(Point1, Point2), RoomData.RoomSize.Z);
	FVector Centre = (Point1 + Point2) / 2.0f;
	Centre.Z = Bounds.Z / 2.0f;

	RoomWalls.Add(CreateWallMesh(Centre, Bounds, Rotation, RoomData.RoomDetails->Wall.StaticMesh,
		RoomData.RoomDetails->Wall.Material, GetRootComponent()));
}

void AMazeRoom::OnRoomOverlapBegin(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (ATheNightMazeCharacter* Player = Cast<ATheNightMazeCharacter>(OtherActor))
	{
		PlayersInRoom.AddUnique(Player);
		if (OnRoomEntered.IsBound())
			OnRoomEntered.Broadcast(this);
	}
}

void AMazeRoom::OnRoomOverlapEnd(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{	
	if (ATheNightMazeCharacter* Player = Cast<ATheNightMazeCharacter>(OtherActor))
	{
		PlayersInRoom.Remove(Player);
		
		if (OnRoomExited.IsBound())
			OnRoomExited.Broadcast(this);
	}
}

void AMazeRoom::SetupRoom(const FMazeRoomData& NewRoomData)
{
	RoomData = NewRoomData;
	
	SetActorLocation(RoomData.RoomLocation);
	
	RoomOverlapBox->SetBoxExtent(RoomData.RoomSize / 2.0f);

	CreateFloors();
}

void AMazeRoom::ResizeMeshToBounds(UStaticMeshComponent* MeshComp, const FVector& Bounds, const FVector& CentreRelative)
{
	const FVector MeshBounds = MeshComp->Bounds.BoxExtent / MeshComp->GetComponentScale();
	const FVector MeshScale = Bounds / MeshBounds / 2.0f;
	
	MeshComp->SetWorldScale3D(MeshScale);
	
	const FVector Offset = MeshComp->GetComponentLocation() - MeshComp->Bounds.Origin;
	MeshComp->SetRelativeLocation(CentreRelative + Offset);
}

UStaticMeshComponent* AMazeRoom::CreateStaticMesh(const FVector& Centre, const FVector& Bounds, UStaticMesh* Mesh, UMaterialInterface* Material, USceneComponent* Parent)
{
	UStaticMeshComponent* NewMesh = NewObject<UStaticMeshComponent>(Parent, UStaticMeshComponent::StaticClass());
	NewMesh->RegisterComponent();
	NewMesh->AttachToComponent(Parent, FAttachmentTransformRules::SnapToTargetIncludingScale);
	NewMesh->SetCollisionResponseToAllChannels(ECR_Block);
	
	NewMesh->SetStaticMesh(Mesh);
	NewMesh->SetMaterial(0, Material);

	ResizeMeshToBounds(NewMesh, Bounds, Centre);

	return NewMesh;
}

UStaticMeshComponent* AMazeRoom::CreateWallMesh(const FVector& Centre, const FVector& Bounds, const FRotator& Rotation, UStaticMesh* Mesh,
	UMaterialInterface* Material, USceneComponent* Parent)
{
	UStaticMeshComponent* NewMesh = CreateStaticMesh(Centre, Bounds, Mesh, Material, Parent);

	NewMesh->SetWorldRotation(Rotation);

	return NewMesh;
}

void AMazeRoom::AddDoor(const EDoorDirection DoorDirection, const FVector& DoorSize, AMazeRoom* ConnectedRoom)
{
	ConnectedRooms.Add(DoorDirection, FMazeRoomDoorway(DoorSize, ConnectedRoom));
}

bool AMazeRoom::IsAConnectedRoomOccupied()
{
	
	for (auto Itr = ConnectedRooms.CreateIterator(); Itr; ++Itr )
	{
		if (AMazeRoom* Room = Itr.Value().Room)
		{
			if (IsValid(Room))
				if (Room->PlayersInRoom.Num() > 0)
					return true;
		}
	}
	return false;
}
