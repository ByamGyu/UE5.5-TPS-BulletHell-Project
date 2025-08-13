#pragma once

#include "CoreMinimal.h"
#include "Engine/DataTable.h"
#include "Engine/StaticMesh.h"
#include "STR_ItemUseInfo.h"
#include "STR_ItemEquipInfo.h"
#include "AllWeaponBase.h"
#include "STR_ItemInfo.generated.h"



USTRUCT(BlueprintType)
struct FSTR_ItemInfo : public FTableRowBase
{
	GENERATED_BODY()


public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FName Name_ItemName;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FText ItemDesc;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	EITEM_TYPE Type_ItemType;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMesh* Mesh_ItemActorMesh;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FLinearColor Color_BaseColor;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FLinearColor Color_EmissiveColor;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FString IconPath_UIItemImage;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FSTR_ItemUseInfo ItemUseInfo;
	
	// 무기 아이템 스폰 관련해서 사용
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TSubclassOf<AAllWeaponBase> WeaponClass = nullptr;
};