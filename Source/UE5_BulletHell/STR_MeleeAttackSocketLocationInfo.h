#pragma once

#include "CoreMinimal.h"
#include "STR_MeleeAttackSocketLocationInfo.generated.h"



USTRUCT(BlueprintType)
struct FSTR_MeleeAttackSocketLocationInfo
{
	GENERATED_BODY()


public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FVector SocketLoc_Start;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FVector SocketLoc_End;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float Collision_Radius;
};