#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "BossBullet.generated.h"

class APlayerCharacter;
class UBoxComponent;

UCLASS()
class BOSSRUSH_API ABossBullet : public AActor
{
	GENERATED_BODY()

public:
	ABossBullet();

protected:
	virtual void BeginPlay() override;

public:
	virtual void Tick(float DeltaTime) override;

private:
	// Collision (optionnel mais propre)
	UPROPERTY(VisibleAnywhere)
	UBoxComponent* CollisionBox;

	// Vitesse
	UPROPERTY(EditAnywhere, Category = "Bullet")
	float Speed = 300.0f;

	// Distance pour toucher le joueur
	UPROPERTY(EditAnywhere, Category = "Bullet")
	float HitDistance = 120.0f;

	// Référence joueur
	UPROPERTY()
	APlayerCharacter* PlayerRef = nullptr;

	// éviter multiple hits
	bool bHasHitPlayer = false;
};