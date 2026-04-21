#include "PlayerCharacter.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Components/InputComponent.h"
#include "Math/UnrealMathUtility.h"
#include "Engine/Engine.h"

APlayerCharacter::APlayerCharacter()
{
	PrimaryActorTick.bCanEverTick = true;

	RightInput = 0.0f;
	UpInput = 0.0f;

	GetCharacterMovement()->MaxWalkSpeed = 300.0f;
	GetCharacterMovement()->SetMovementMode(MOVE_Walking);
}

void APlayerCharacter::BeginPlay()
{
	Super::BeginPlay();

	// Widget des cœurs
	if (IsLocallyControlled() && HeartsWidgetClass)
	{
		UUserWidget* HeartsWidget = CreateWidget<UUserWidget>(GetWorld(), HeartsWidgetClass);
		if (HeartsWidget)
		{
			HeartsWidget->AddToViewport();

			if (GEngine)
			{
				GEngine->AddOnScreenDebugMessage(-1, 2.f, FColor::Cyan, TEXT("Hearts Widget OK"));
			}
		}
	}

	// Widget du score
	if (IsLocallyControlled() && ScoreWidgetClass)
	{
		if (GEngine)
		{
			GEngine->AddOnScreenDebugMessage(-1, 2.f, FColor::Blue, TEXT("ScoreWidgetClass OK"));
		}

		UUserWidget* ScoreWidget = CreateWidget<UUserWidget>(GetWorld(), ScoreWidgetClass);
		if (ScoreWidget)
		{
			ScoreWidget->AddToViewport();

			if (GEngine)
			{
				GEngine->AddOnScreenDebugMessage(-1, 2.f, FColor::Blue, TEXT("Score Widget Created"));
			}
		}
		else
		{
			if (GEngine)
			{
				GEngine->AddOnScreenDebugMessage(-1, 2.f, FColor::Red, TEXT("ScoreWidget FAILED to create"));
			}
		}
	}
	else
	{
		if (GEngine)
		{
			GEngine->AddOnScreenDebugMessage(-1, 2.f, FColor::Red, TEXT("ScoreWidgetClass NULL"));
		}
	}
}

void APlayerCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	// pas de diagonale : priorité à gauche/droite
	if (FMath::Abs(RightInput) > 0.0f)
	{
		AddMovementInput(FVector(1.f, 0.f, 0.f), RightInput);
	}
	else if (FMath::Abs(UpInput) > 0.0f)
	{
		AddMovementInput(FVector(0.f, 1.f, 0.f), UpInput);
	}
}

void APlayerCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	PlayerInputComponent->BindAxis("MoveRight", this, &APlayerCharacter::MoveRight);
	PlayerInputComponent->BindAxis("MoveUp", this, &APlayerCharacter::MoveUp);
}

void APlayerCharacter::MoveRight(float Value)
{
	RightInput = Value;
}

void APlayerCharacter::MoveUp(float Value)
{
	UpInput = Value;
}

void APlayerCharacter::AddScore(int Amount)
{
	Score += Amount;

	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(
			-1,
			1.5f,
			FColor::Green,
			FString::Printf(TEXT("Score = %d"), Score)
		);
	}
}

void APlayerCharacter::TakeDamageFromBullet(int DamageAmount)
{
	Lives -= DamageAmount;

	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(
			-1,
			1.5f,
			FColor::Red,
			FString::Printf(TEXT("Player hit! Lives = %d"), Lives)
		);
	}

	if (Lives <= 0)
	{
		Lives = 0;

		if (GEngine)
		{
			GEngine->AddOnScreenDebugMessage(
				-1,
				3.0f,
				FColor::Red,
				TEXT("GAME OVER")
			);
		}

		Destroy();
	}
}