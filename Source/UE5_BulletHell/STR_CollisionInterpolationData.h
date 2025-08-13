#pragma once

#include "CoreMinimal.h"
#include "STR_CollisionInterpolationData.generated.h"



USTRUCT(BlueprintType)
struct FSTR_CollisionInterpolationData
{
	GENERATED_BODY()


public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool IsUseCollisionInterpolation = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int InterpolationNum = 0;
};