#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "BossEnemy.generated.h"

class APlayerCharacter;
class ABossBullet;

UCLASS()
class BOSSRUSH_API ABossEnemy : public AActor
{
	GENERATED_BODY()

public:
	ABossEnemy();

protected:
	virtual void BeginPlay() override;

public:
	virtual void Tick(float DeltaTime) override;

private:
	void FireBullet();
	void ResetFire();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Boss", meta = (AllowPrivateAccess = "true"))
	float MoveSpeed = 150.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Boss", meta = (AllowPrivateAccess = "true"))
	float AlignTolerance = 10.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Boss", meta = (AllowPrivateAccess = "true"))
	float FireCooldown = 1.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Boss", meta = (AllowPrivateAccess = "true"))
	TSubclassOf<ABossBullet> BulletClass;

	UPROPERTY()
	APlayerCharacter* PlayerRef = nullptr;

	bool bCanFire = true;

	FTimerHandle FireCooldownHandle;
};