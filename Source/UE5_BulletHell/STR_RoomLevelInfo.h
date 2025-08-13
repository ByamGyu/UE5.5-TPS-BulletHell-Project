#pragma once

#include "CoreMinimal.h"
#include "STR_RoomLevelSpawnedMonsterInfo.h"
#include "STR_RoomLevelInfo.generated.h"



USTRUCT(BlueprintType)
struct FSTR_RoomLevelInfo
{
	GENERATED_BODY()


public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool IsClearThisRoom = false; // true면 문 동작하게

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FName PrevRoomName; // 이전 방 이름
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FName NextRoomName; // 다음 방 이름

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FVector EntranceLoc;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FVector ExitLoc;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool IsItemSpawnerActive = false;
};