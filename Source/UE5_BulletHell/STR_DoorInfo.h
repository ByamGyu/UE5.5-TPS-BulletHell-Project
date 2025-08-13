#pragma once

#include "CoreMinimal.h"
#include "STR_DoorInfo.generated.h"



USTRUCT(BlueprintType)
struct FSTR_DoorInfo
{
	GENERATED_BODY()


public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	AActor* DoorActor = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FString MapPath_Load = TEXT("");
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FString MapPath_UnLoad = TEXT("");

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FVector MapLoadLoc = FVector::ZeroVector;
};