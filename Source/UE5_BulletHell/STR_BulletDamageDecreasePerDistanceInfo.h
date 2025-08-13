#pragma once

#include "CoreMinimal.h"
#include "STR_BulletDamageDecreasePerDistanceInfo.generated.h"



USTRUCT(BlueprintType)
struct FSTR_BulletDamageDecreasePerDistanceInfo
{
	GENERATED_BODY()


public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool IsUseBulletDamageDecreasePerDistance = false;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float DamageDecreaseRatioPer1Meter = 0.0f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float DecreaseMaxValue = 0.75f; // 대미지 최소 비율 (탄환 최소 대미지: 대미지 * DecreaseMaxValue)
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float DecreaseActiveMinLength = 0.0f; // 대미지 감소 시작하는 거리
};