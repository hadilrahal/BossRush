#include "PickupSpawner.h"
#include "PickupActor.h"
#include "Components/SceneComponent.h"
#include "Engine/Engine.h"
#include "Engine/World.h"
#include "TimerManager.h"

APickupSpawner::APickupSpawner()
{
	PrimaryActorTick.bCanEverTick = false;

	SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));
	RootComponent = SceneRoot;
}

void APickupSpawner::BeginPlay()
{
	Super::BeginPlay();

	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Cyan, TEXT("Spawner BeginPlay OK"));
	}

	GetWorldTimerManager().SetTimer(
		SpawnTimerHandle,
		this,
		&APickupSpawner::SpawnPickup,
		SpawnInterval,
		true,
		FirstSpawnDelay
	);
}

void APickupSpawner::SpawnPickup()
{
	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(-1, 2.f, FColor::Green, TEXT("SpawnPickup called"));
	}

	if (!PickupClass)
	{
		if (GEngine)
		{
			GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Red, TEXT("PickupClass is NULL"));
		}
		return;
	}

	FVector SpawnLocation = GetRandomTileCenter();
	FRotator SpawnRotation = FRotator::ZeroRotator;

	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(
			-1,
			5.f,
			FColor::White,
			FString::Printf(
				TEXT("Spawn Location: X=%.1f Y=%.1f Z=%.1f"),
				SpawnLocation.X,
				SpawnLocation.Y,
				SpawnLocation.Z
			)
		);
	}

	APickupActor* SpawnedPickup = GetWorld()->SpawnActor<APickupActor>(PickupClass, SpawnLocation, SpawnRotation);

	if (SpawnedPickup)
	{
		if (GEngine)
		{
			GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Yellow, TEXT("Pickup spawned successfully"));
		}
	}
	else
	{
		if (GEngine)
		{
			GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Red, TEXT("SpawnActor FAILED"));
		}
	}
}

FVector APickupSpawner::GetRandomTileCenter() const
{
	FVector Center = GetActorLocation();

	int32 RandomRow = FMath::RandRange(0, Rows - 1);
	int32 RandomColumn = FMath::RandRange(0, Columns - 1);

	float StartX = Center.X - ((Columns - 1) * TileSize * 0.5f);
	float StartY = Center.Y - ((Rows - 1) * TileSize * 0.5f);

	float SpawnX = StartX + (RandomColumn * TileSize);
	float SpawnY = StartY + (RandomRow * TileSize);
	float SpawnZ = Center.Z + ZOffset;

	return FVector(SpawnX, SpawnY, SpawnZ);
}