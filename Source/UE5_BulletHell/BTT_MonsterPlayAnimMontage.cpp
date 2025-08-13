#include "BTT_MonsterPlayAnimMontage.h"

#include "AIController.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "Animation/AnimInstance.h"
#include "AllMonsterBase.h"
#include "Components/SkeletalMeshComponent.h"
#include <Engine/Engine.h>
#include "MyMaths.h"



UBTT_MonsterPlayAnimMontage::UBTT_MonsterPlayAnimMontage()
{	
	NodeName = "BTT_MonsterPlayAnimMontage";	
	bNotifyTick = false;
	bNotifyTaskFinished = true; // 종료될 때 OnTaskFinished 함수가 자동 호출


	bCreateNodeInstance = true;
}

EBTNodeResult::Type UBTT_MonsterPlayAnimMontage::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	EBTNodeResult::Type Result = Super::ExecuteTask(OwnerComp, NodeMemory);


	OwnerBT = &OwnerComp;
	OwnerActor = Cast<AAllMonsterBase>(OwnerComp.GetAIOwner()->GetPawn());
	UAnimInstance* tmpAnimInstance = OwnerActor->GetMesh()->GetAnimInstance();

	if (OwnerActor != nullptr && tmpAnimInstance != nullptr && AnimMontage != nullptr)
	{
		// 모션워핑 기능 관련 정보를 입력했으면 유효한지 확인하고 모션워핑 타깃 설정을 함
		if (MotionWarpInfo.IsUseMotionWarping == true)
		{
			if (MotionWarpInfo.IsWarpTargetIsActor == true && MotionWarpInfo.IsWarpTargetIsLoction == false)
			{
				AActor* tmpActor = Cast<AActor>(OwnerComp.GetBlackboardComponent()->GetValueAsObject((MotionWarpInfo.BBKey.SelectedKeyName)));
				if (IsValid(tmpActor))
				{
					OwnerActor->SetMotionWarpingTarget(tmpActor, MotionWarpInfo.Offset, MotionWarpInfo.IsFollowTarget);
				}
			}

			if (MotionWarpInfo.IsWarpTargetIsActor == false && MotionWarpInfo.IsWarpTargetIsLoction == true)
			{
				FVector tmpLoc = OwnerComp.GetBlackboardComponent()->GetValueAsVector(MotionWarpInfo.BBKey.SelectedKeyName);
				if (tmpLoc != FVector::ZeroVector)
				{
					OwnerActor->SetMotionWarpingLoc(tmpLoc, MotionWarpInfo.Offset);
				}
			}
		}		

		if (IsUseTurnAnimInfo.IsThisAnimTurnAnim == true)
		{
			AActor* tmpTarget = Cast<AActor>(OwnerBT->GetBlackboardComponent()->GetValueAsObject(FName("Target")));
			
			if (IsValid(tmpTarget))
			{
				FVector tmpTargetCurLoc = tmpTarget->GetActorLocation();

				float tmpAngle = MyMath::GetRelativeAngleFromTarget(
					OwnerActor->GetActorLocation(),
					OwnerActor->GetActorForwardVector(),
					tmpTargetCurLoc,
					false);

				// 각도가 너무 작으면 애니메이션을 실행하지 않고 성공 반환함
				if (tmpAngle <= IsUseTurnAnimInfo.AngleLimit && tmpAngle >= -IsUseTurnAnimInfo.AngleLimit)
				{
					return EBTNodeResult::Succeeded;
				}
				else
				{
					if (EMonsterState != EENEMY_STATE::NONE)	OwnerActor->SetState(EMonsterState);
					float tmpAnimLength = OwnerActor->MyPlayAnimMontage(AnimMontage, PlayRate);

					// 델리게이트 충돌 방지(개별 애니메이션 델리게이트 등록)
					FOnMontageEnded EndDelegate;
					EndDelegate.BindUObject(this, &UBTT_MonsterPlayAnimMontage::OnMontageFinished);
					tmpAnimInstance->Montage_SetEndDelegate(EndDelegate, AnimMontage);

					return EBTNodeResult::InProgress;
				}
			}
			else
			{
				return EBTNodeResult::Failed;
			}
		}
		else
		{
			if (EMonsterState != EENEMY_STATE::NONE)	OwnerActor->SetState(EMonsterState);
			float tmpAnimLength = OwnerActor->MyPlayAnimMontage(AnimMontage, PlayRate);

			// 델리게이트 충돌 방지(개별 애니메이션 델리게이트 등록)
			FOnMontageEnded EndDelegate;
			EndDelegate.BindUObject(this, &UBTT_MonsterPlayAnimMontage::OnMontageFinished);
			tmpAnimInstance->Montage_SetEndDelegate(EndDelegate, AnimMontage);

			return EBTNodeResult::InProgress;
		}
		
	}
	else
	{
		if (GEngine != nullptr) GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Red, TEXT("UBTT_MonsterPlayAnimMontage::ExecuteTask: Something is nullptr"));
		return EBTNodeResult::Failed;
	}

}

void UBTT_MonsterPlayAnimMontage::OnTaskFinished(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, EBTNodeResult::Type TaskResult)
{
	Super::OnTaskFinished(OwnerComp, NodeMemory, TaskResult);
}

EBTNodeResult::Type UBTT_MonsterPlayAnimMontage::AbortTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	Super::AbortTask(OwnerComp, NodeMemory);


	return EBTNodeResult::Aborted;
}

void UBTT_MonsterPlayAnimMontage::OnMontageFinished(UAnimMontage* Montage, bool bInterrupted)
{
	if (OwnerBT != nullptr)
	{
		if (bInterrupted == true) FinishLatentTask(*OwnerBT, EBTNodeResult::Failed);
		else FinishLatentTask(*OwnerBT, EBTNodeResult::Succeeded);
	}
}
