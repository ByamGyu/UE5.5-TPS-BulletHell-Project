#include "MonsterSpawner.h"

#include "ObjectPoolSubsystem.h"



AMonsterSpawner::AMonsterSpawner()
{
	PrimaryActorTick.bCanEverTick = false;
}

void AMonsterSpawner::BeginPlay()
{
	Super::BeginPlay();	


	World = GetWorld();
	ObjectPoolSubsystem = GetWorld()->GetSubsystem<UObjectPoolSubsystem>();
}

void AMonsterSpawner::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

UObjectPoolSubsystem* AMonsterSpawner::GetObjectPoolSubsystem()
{
	if (World == nullptr)
	{
		World = GetWorld();
		if (World == nullptr)
		{
			GEngine->AddOnScreenDebugMessage(-1, 3.f, FColor::Red, TEXT("ObjectPoolSubsystem::GetObjectPoolSubsystem: World Is Nullptr"));
			return nullptr;
		}
	}

	if (ObjectPoolSubsystem == nullptr)
	{
		ObjectPoolSubsystem = GetWorld()->GetSubsystem<UObjectPoolSubsystem>();
		if (ObjectPoolSubsystem == nullptr)
		{
			GEngine->AddOnScreenDebugMessage(-1, 3.f, FColor::Red, TEXT("ObjectPoolSubsystem::GetObjectPoolSubsystem: SomeThing Wrong"));
			return nullptr;
		}
		else return ObjectPoolSubsystem;
	}


	GEngine->AddOnScreenDebugMessage(-1, 3.f, FColor::Red, TEXT("ObjectPoolSubsystem::GetObjectPoolSubsystem: SomeThing Wrong"));
	return nullptr;
}

void AMonsterSpawner::CheckAllMonstersDead()
{
	CheckAllMonstersDead_BPCall();
}