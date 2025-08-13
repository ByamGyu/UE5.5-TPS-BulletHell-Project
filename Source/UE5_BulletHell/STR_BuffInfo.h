#pragma once

#include "CoreMinimal.h"
#include "define.h"
#include "STR_BuffInfo.generated.h"



USTRUCT(BlueprintType)
struct FSTR_BuffInfo
{
	GENERATED_BODY()


public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	EBUFFTYPE BuffType = EBUFFTYPE::NONE;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float BuffValue = 0.0f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool IsBuff = true;
};