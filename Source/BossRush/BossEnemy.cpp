#include "BossEnemy.h"
#include "PlayerCharacter.h"
#include "BossBullet.h"
#include "Kismet/GameplayStatics.h"
#include "TimerManager.h"
#include "Engine/World.h"

ABossEnemy::ABossEnemy()
{
	PrimaryActorTick.bCanEverTick = true;
}

void ABossEnemy::BeginPlay()
{
	Super::BeginPlay();

	PlayerRef = Cast<APlayerCharacter>(UGameplayStatics::GetPlayerCharacter(GetWorld(), 0));
}

void ABossEnemy::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (!PlayerRef)
	{
		return;
	}

	FVector BossLocation = GetActorLocation();
	FVector PlayerLocation = PlayerRef->GetActorLocation();

	float DeltaX = PlayerLocation.X - BossLocation.X;

	// Le boss suit le joueur seulement sur X
	if (FMath::Abs(DeltaX) > AlignTolerance)
	{
		float Direction = FMath::Sign(DeltaX);
		BossLocation.X += Direction * MoveSpeed * DeltaTime;
		SetActorLocation(BossLocation);
	}
	else
	{
		// Aligné sur X -> tirer
		if (bCanFire)
		{
			FireBullet();
			bCanFire = false;
			GetWorldTimerManager().SetTimer(FireCooldownHandle, this, &ABossEnemy::ResetFire, FireCooldown, false);
		}
	}
}

void ABossEnemy::FireBullet()
{
	if (!BulletClass)
	{
		return;
	}

	FVector SpawnLocation = GetActorLocation();
	SpawnLocation.Y -= -80.0f;   // spawn sous le boss

	FRotator SpawnRotation = FRotator::ZeroRotator;

	GetWorld()->SpawnActor<ABossBullet>(BulletClass, SpawnLocation, SpawnRotation);
}

void ABossEnemy::ResetFire()
{
	bCanFire = true;
}