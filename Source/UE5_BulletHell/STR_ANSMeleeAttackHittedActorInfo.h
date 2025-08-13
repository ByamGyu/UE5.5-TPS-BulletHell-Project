#pragma once

#include "CoreMinimal.h"
#include "STR_ANSMeleeAttackHittedActorInfo.generated.h"



USTRUCT(BlueprintType)
struct FSTR_ANSMeleeAttackHittedActorInfo
{
	GENERATED_BODY()


public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	AActor* HittedActor;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float TimeAfterHit;
};