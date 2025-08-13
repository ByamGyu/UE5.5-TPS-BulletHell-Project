#pragma once

#include "CoreMinimal.h"
#include "STR_DrawDebugInfo.generated.h"


USTRUCT(BlueprintType)
struct FSTR_DrawDebugInfo
{
	GENERATED_BODY()


public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool IsDrawDebug = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float DrawDebugTime = 1.0f;
};