#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTTaskNode.h"
#include "define.h"
#include "STR_MotionWarpingTargetInfo.h"
#include "BTT_MonsterPlaySandevistan.generated.h"

class AAllMonsterBase;
class UAnimMontage;



UCLASS()
class UE5_BULLETHELL_API UBTT_MonsterPlaySandevistan : public UBTTaskNode
{
	GENERATED_BODY()
	

public:
	UBTT_MonsterPlaySandevistan();


protected:
	EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;
	void OnTaskFinished(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, EBTNodeResult::Type TaskResult) override;
	EBTNodeResult::Type AbortTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;


public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FBlackboardKeySelector EQSLocKey;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAnimMontage* AM_SideWalk_L;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAnimMontage* AM_SideWalk_R;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float PlayRate = 1.0f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool IsPrintDebug = false;
	// 상태 전환이 필요할 때 사용
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	EENEMY_STATE EMonsterState = EENEMY_STATE::NONE;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FSTR_MotionWarpingTargetInfo MotionWarpInfo;


	// 필요 정보
	UBehaviorTreeComponent* OwnerBT = nullptr;
	AAllMonsterBase* OwnerActor = nullptr;

	// 델리게이트
	UFUNCTION()
	void OnMontageFinished(UAnimMontage* Montage, bool bInterrupted);
};
