#pragma once

#include "CoreMinimal.h"
#include "STR_DrawDebugInfo.h"
#include "BehaviorTree/BTService.h"
#include "BTS_DetectPlayerCharacter.generated.h"



UCLASS()
class UE5_BULLETHELL_API UBTS_DetectPlayerCharacter : public UBTService
{
	GENERATED_BODY()
	


public:
	UBTS_DetectPlayerCharacter();


protected:
	virtual void TickNode(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds) override;


public:
	UPROPERTY(EditAnywhere, BlueprintReadwrite)
	float DetectRadius;
	UPROPERTY(EditAnywhere, BlueprintReadwrite)
	float TargetOffRadius;

	// 180을 입력하면 정면 전체를 의미함.
	// 360을 입력하면 모든 범위 시야를 의미함.
	UPROPERTY(EditAnywhere, BlueprintReadwrite)
	float ViewAngle;
	UPROPERTY(EditAnywhere, BlueprintReadwrite)
	FName ViewSocketName;

	UPROPERTY(EditAnywhere, BlueprintReadwrite)
	bool IsUseForgetPlayerWhenPlayerDisappearFromSight = false;

	UPROPERTY(EditAnywhere, BlueprintReadwrite)
	FSTR_DrawDebugInfo DrawDebugInfo;

	UPROPERTY()
	UWorld* World;
};
