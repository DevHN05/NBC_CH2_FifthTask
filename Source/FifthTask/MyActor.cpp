#include "MyActor.h"
#include "Engine/Engine.h"

AMyActor::AMyActor()
{
 	PrimaryActorTick.bCanEverTick = true;
}

void AMyActor::BeginPlay()
{
	Super::BeginPlay();
	
	for (int i = 0; i < 10; i++)
	{
		TriggerEventWithProbability(50.0f);
	}
}

void AMyActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void AMyActor::MoveActor(const FVector& NewLocation)
{
	SetActorLocation(NewLocation);
	
	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(-1, 3.0f, FColor::Blue, FString::Printf(TEXT("New Actor Location: %s"), *NewLocation.ToString()));
	}
}

void AMyActor::TurnActor(const FRotator& NewRotation)
{
	SetActorRotation(NewRotation);
	
	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(-1, 3.0f, FColor::Blue, FString::Printf(TEXT("New Actor Rotation: %s"), *NewRotation.ToString()));
	}
}

void AMyActor::TriggerEventWithProbability(float Probability)
{
	int32 RandomValue = FMath::RandRange(0, 100);
	
	if (RandomValue <= Probability)
	{
		MoveActor(FVector(FMath::RandRange(0.0f, 100.0f), FMath::RandRange(0.0f, 100.0f), FMath::RandRange(0.0f, 100.0f)));
		TurnActor(FRotator(FMath::RandRange(0.0f, 100.0f), FMath::RandRange(0.0f, 100.0f), FMath::RandRange(0.0f, 100.0f)));
	}
	else
	{
		if (GEngine)
		{
			GEngine->AddOnScreenDebugMessage(-1, 3.0f, FColor::Red, FString::Printf(TEXT("Nothing Happened!")));
		}
	}
}
