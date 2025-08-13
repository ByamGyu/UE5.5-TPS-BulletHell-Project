#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTTaskNode.h"
#include "define.h"
#include "STR_MotionWarpingTargetInfo.h"
#include "STR_TurnAnimInfo.h"
#include "BTT_MonsterPlayAnimMontage.generated.h"

class AAllMonsterBase;
class UAnimMontage;



UCLASS()
class UE5_BULLETHELL_API UBTT_MonsterPlayAnimMontage : public UBTTaskNode
{
	GENERATED_BODY()
	

public:
	UBTT_MonsterPlayAnimMontage();


protected:
	EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;
	void OnTaskFinished(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, EBTNodeResult::Type TaskResult) override;
	EBTNodeResult::Type AbortTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;


protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAnimMontage* AnimMontage;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float PlayRate = 1.0f;
	// 상태 전환이 필요할 때 사용
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	EENEMY_STATE EMonsterState = EENEMY_STATE::NONE;	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FSTR_TurnAnimInfo IsUseTurnAnimInfo;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FSTR_MotionWarpingTargetInfo MotionWarpInfo;


	// 필요 정보
	UBehaviorTreeComponent* OwnerBT = nullptr;
	AAllMonsterBase* OwnerActor = nullptr;

	// 델리게이트
	UFUNCTION()
	void OnMontageFinished(UAnimMontage* Montage, bool bInterrupted);
};
