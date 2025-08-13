#pragma once

#include "CoreMinimal.h"
#include "Engine/DataTable.h"
#include "STR_AnimMontageSimpleInfo.generated.h"

class UAnimMontage;



USTRUCT(BlueprintType)
struct FSTR_AnimMontageSimpleInfo : public FTableRowBase
{
	GENERATED_BODY()


public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FName AnimationName;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAnimMontage* AnimMontage;
};