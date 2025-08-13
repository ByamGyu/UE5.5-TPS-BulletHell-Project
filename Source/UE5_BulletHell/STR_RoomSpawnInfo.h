#pragma once

#include "CoreMinimal.h"
#include "STR_RoomSpawnInfo.generated.h"



USTRUCT(BlueprintType)
struct FSTR_RoomSpawnInfo
{
	GENERATED_BODY()


public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	AActor* SpawnPointActor;
};