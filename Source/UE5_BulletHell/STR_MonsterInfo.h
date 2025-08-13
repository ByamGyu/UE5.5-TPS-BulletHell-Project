#pragma once

#include "CoreMinimal.h"
#include "Engine/DataTable.h"
#include "STR_AnimMontageSimpleInfo.h"
#include "STR_MonsterInfo.generated.h"

class UNiagaraSystem;
class UParticleSystem;
class UAnimMontage;



USTRUCT(BlueprintType)
struct FSTR_MonsterInfo : public FTableRowBase
{
	GENERATED_BODY()


public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float MaxHP;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float Damage = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float MoveSpeed = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float FireInterval = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float MeleeAttackInterval = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 Score;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UNiagaraSystem* NS_SpawnEffect;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UParticleSystem* PS_SpawnEffect;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<FSTR_AnimMontageSimpleInfo> arr_SpawnAnimMontages;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<FSTR_AnimMontageSimpleInfo> arr_HitAnimMontages_WithDirection;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<FSTR_AnimMontageSimpleInfo> arr_DeathAnimMontages_WithDirection;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<FSTR_AnimMontageSimpleInfo> arr_ETCAnimMontages;
};