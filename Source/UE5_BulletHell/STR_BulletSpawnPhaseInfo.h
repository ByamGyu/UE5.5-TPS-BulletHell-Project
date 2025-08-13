#pragma once

#include "CoreMinimal.h"
#include "STR_BulletSpawnPhaseInfo.generated.h"



USTRUCT(BlueprintType)
struct FSTR_BulletSpawnPhaseInfo
{
	GENERATED_BODY()


public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool IsUseBulletSpawnPhaseInfo = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int MinimumPhaseToActive = 0;
};