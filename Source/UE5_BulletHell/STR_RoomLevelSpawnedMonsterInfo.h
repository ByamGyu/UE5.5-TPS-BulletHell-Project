#pragma once

#include "CoreMinimal.h"
#include "AllMonsterBase.h"
#include "STR_RoomLevelSpawnedMonsterInfo.generated.h"



USTRUCT(BlueprintType)
struct FSTR_RoomLevelSpawnedMonsterInfo
{
	GENERATED_BODY()


public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TSubclassOf<AAllMonsterBase> MonsterClass = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float LastHPRatio = 1.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FVector LastLocation = FVector::ZeroVector;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FRotator LastRotation = FRotator::ZeroRotator;
};