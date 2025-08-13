#pragma once

#include "CoreMinimal.h"
#include "Engine/DataTable.h"
#include "define.h"
#include "STR_ItemUseInfo.generated.h"



USTRUCT(BlueprintType)
struct FSTR_ItemUseInfo : public FTableRowBase
{
	GENERATED_BODY()


public:	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int Time_BuffDuration = 0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float Recover_HPRatioValue = 0.0f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int Add_MaxHPChangeValue = 0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float Add_MaxMoveSpeedPercentValue = 0.0f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float Add_DamagePercentValue = 0.0f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float Add_AttackSpeedPercentValue = 0.0f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float Add_DefensivePercentValue = 0.0f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool Effect_IsBuff = true;
};