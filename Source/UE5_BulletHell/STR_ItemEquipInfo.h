#pragma once

#include "CoreMinimal.h"
#include "Engine/DataTable.h"
#include "STR_ItemEquipInfo.generated.h"



USTRUCT(BlueprintType)
struct FSTR_ItemEquipInfo : public FTableRowBase
{
	GENERATED_BODY()


public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UDataTable* WeaponDataTable;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FDataTableRowHandle DataTableHandle;
};