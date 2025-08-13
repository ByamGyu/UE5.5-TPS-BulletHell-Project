#pragma once

#include "CoreMinimal.h"
#include "STR_MeleeAttackSocketInfo.generated.h"



USTRUCT(BlueprintType)
struct FSTR_MeleeAttackSocketInfo
{
	GENERATED_BODY()


public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FName SocketName_Start;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FName SocketName_End;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float Collision_Radius;
};