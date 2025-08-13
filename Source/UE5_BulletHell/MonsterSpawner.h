#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "MonsterSpawner.generated.h"

class UObjectPoolSubsystem;
class ASubLevelManager;



UCLASS()
class UE5_BULLETHELL_API AMonsterSpawner : public AActor
{
	GENERATED_BODY()
	
public:
	AMonsterSpawner();

protected:
	virtual void BeginPlay() override;

public:
	virtual void Tick(float DeltaTime) override;



protected:
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	UStaticMeshComponent* Mesh;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	UObjectPoolSubsystem* ObjectPoolSubsystem;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	UWorld* World;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	ASubLevelManager* SubLevelManager;


public:
	UFUNCTION(BlueprintCallable, Category = "MonsterSpawner")
	UObjectPoolSubsystem* GetObjectPoolSubsystem();

	UFUNCTION(BlueprintCallable)
	void CheckAllMonstersDead();
	UFUNCTION(BlueprintImplementableEvent)
	void CheckAllMonstersDead_BPCall();
};
