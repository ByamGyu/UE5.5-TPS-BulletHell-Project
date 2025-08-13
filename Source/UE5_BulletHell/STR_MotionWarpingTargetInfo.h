#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BehaviorTreeTypes.h"
#include "STR_MotionWarpingTargetInfo.generated.h"



USTRUCT(BlueprintType)
struct FSTR_MotionWarpingTargetInfo
{
	GENERATED_BODY()


public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool IsUseMotionWarping = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool IsWarpTargetIsActor = true;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool IsWarpTargetIsLoction = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FBlackboardKeySelector BBKey;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FVector Offset = FVector(0.0f, 0.0f, 0.0f);

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool IsFollowTarget = false;
};