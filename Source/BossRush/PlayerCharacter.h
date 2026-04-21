#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "Blueprint/UserWidget.h"
#include "PlayerCharacter.generated.h"

UCLASS()
class BOSSRUSH_API APlayerCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	APlayerCharacter();

protected:
	virtual void BeginPlay() override;

public:
	virtual void Tick(float DeltaTime) override;
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	// dégâts reçus
	void TakeDamageFromBullet(int DamageAmount);

	// ajouter score
	UFUNCTION(BlueprintCallable, Category = "Player")
	void AddScore(int Amount);

	// vies actuelles
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Player")
	int Lives = 3;

	// score actuel
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Player")
	int Score = 0;

	// UI (widget cœurs)
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "UI")
	TSubclassOf<UUserWidget> HeartsWidgetClass;

	// UI (widget score)
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "UI")
	TSubclassOf<UUserWidget> ScoreWidgetClass;

private:
	void MoveRight(float Value);
	void MoveUp(float Value);

	float RightInput;
	float UpInput;
};