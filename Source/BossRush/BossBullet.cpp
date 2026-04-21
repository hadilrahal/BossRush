#include "BossBullet.h"
#include "Components/BoxComponent.h"
#include "PlayerCharacter.h"
#include "Kismet/GameplayStatics.h"
#include "Engine/Engine.h"

ABossBullet::ABossBullet()
{
	PrimaryActorTick.bCanEverTick = true;

	// Collision box (pas obligatoire mais propre)
	CollisionBox = CreateDefaultSubobject<UBoxComponent>(TEXT("CollisionBox"));
	RootComponent = CollisionBox;

	CollisionBox->SetBoxExtent(FVector(20.f, 20.f, 20.f));
	CollisionBox->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	InitialLifeSpan = 5.0f;
}

void ABossBullet::BeginPlay()
{
	Super::BeginPlay();

	// Trouver le joueur
	PlayerRef = Cast<APlayerCharacter>(UGameplayStatics::GetPlayerCharacter(GetWorld(), 0));

	// Debug
	if (GEngine)
	{
		if (PlayerRef)
		{
			GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Green, TEXT("PlayerRef OK"));
		}
		else
		{
			GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Red, TEXT("PlayerRef NULL"));
		}
	}
}

void ABossBullet::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	// Mouvement (ton système gardé)
	FVector NewLocation = GetActorLocation();
	NewLocation.Y -= -Speed * DeltaTime;
	SetActorLocation(NewLocation);

	if (!PlayerRef || bHasHitPlayer)
	{
		return;
	}

	// Distance bullet → joueur
	float DistanceToPlayer = FVector::Dist(GetActorLocation(), PlayerRef->GetActorLocation());

	// Debug distance
	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(
			1,
			0.0f,
			FColor::Yellow,
			FString::Printf(TEXT("Distance: %f"), DistanceToPlayer)
		);
	}

	// Hit
	if (DistanceToPlayer <= HitDistance)
	{
		bHasHitPlayer = true;

		if (GEngine)
		{
			GEngine->AddOnScreenDebugMessage(
				2,
				2.0f,
				FColor::Red,
				TEXT("HIT PLAYER")
			);
		}

		PlayerRef->TakeDamageFromBullet(1);
		Destroy();
	}
}