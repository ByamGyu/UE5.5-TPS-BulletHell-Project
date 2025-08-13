#pragma once

#include "CoreMinimal.h"
#include "STR_TurnAnimInfo.generated.h"



USTRUCT(BlueprintType)
struct FSTR_TurnAnimInfo
{
	GENERATED_BODY()


public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool IsThisAnimTurnAnim = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float AngleLimit = 10.0f;
};