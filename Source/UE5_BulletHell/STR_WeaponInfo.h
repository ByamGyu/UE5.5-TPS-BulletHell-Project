#pragma once

#include "CoreMinimal.h"
#include "Engine/DataTable.h"
#include "define.h"
#include "AllBulletBase.h"
#include "STR_WeaponInfo.generated.h"



USTRUCT(BlueprintType)
struct FSTR_WeaponInfo : public FTableRowBase
{
	GENERATED_BODY()


public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TSubclassOf<AAllBulletBase> BulletClass = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	EEQUIPMENT_STATE WeaponType = EEQUIPMENT_STATE::NONE;

	// 원거리 무기 대미지는 FPS 형식으로 계산할 것
	// 근거리 무기 대미지는 캐릭터 대미지 * DamageMultiply로 계산할 것
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float DamageMultiply = -1.0f;

	// 근접 무기 재사용 시간(근거리 무기 옵션)
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float MeleeAttackInterval = -1.0f;

	// 탄창 크기(원거리 무기 옵션, 라이플이 25)
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int MaxAmmo = -1;
	// 탄 분산도(원거리 무기 옵션, 라이플이 0.05f, 0.1만 넘어가도 파멸적으로 변함!)
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float Dispersion = -1.0f;
	// 탄 포집도(원거리 무기 옵션, 라이플이 3.0f)
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float Exponent = -1.0f;
	// 탄 발사 간격(원거리 무기 옵션, 라이플이 0.175f)
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float RangeAttackInterval = -1.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FString IconPath_Crosshair_OutLine = FString("");

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FString IconPath_Crosshair_Dot = FString("");

	// DT_ItemInfo의 이 무기에 대한 정보가 있어야 함
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FDataTableRowHandle DTRowHandle_AboutDTItemInfo;
};