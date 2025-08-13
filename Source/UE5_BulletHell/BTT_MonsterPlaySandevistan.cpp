#include "BTT_MonsterPlaySandevistan.h"

#include "AIController.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "Animation/AnimInstance.h"
#include "AllMonsterBase.h"
#include "Components/SkeletalMeshComponent.h"
#include <Engine/Engine.h>



UBTT_MonsterPlaySandevistan::UBTT_MonsterPlaySandevistan()
{
	NodeName = "BTT_MonsterPlaySandevistan";
	bNotifyTick = false;
	bNotifyTaskFinished = true; // 종료될 때 OnTaskFinished 함수가 자동 호출
}

EBTNodeResult::Type UBTT_MonsterPlaySandevistan::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	EBTNodeResult::Type Result = Super::ExecuteTask(OwnerComp, NodeMemory);

	OwnerBT = &OwnerComp;
	OwnerActor = Cast<AAllMonsterBase>(OwnerComp.GetAIOwner()->GetPawn());
	UAnimInstance* tmpAnimInstance = OwnerActor->GetMesh()->GetAnimInstance();
	FVector MoveLoc = FVector::ZeroVector;


	if (OwnerBT != nullptr)
	{
		MoveLoc = OwnerBT->GetBlackboardComponent()->GetValueAsVector(EQSLocKey.SelectedKeyName);
		if (MoveLoc == FVector::ZeroVector) return EBTNodeResult::Failed;
	}
	else return EBTNodeResult::Failed;

	FVector OwnerForward = OwnerActor->GetActorForwardVector();	
	OwnerForward.Z = 0.0f;
	OwnerForward.Normalize();

	FVector tmpDir;
	if (MoveLoc != FVector::ZeroVector)
	{
		tmpDir = (MoveLoc - OwnerActor->GetActorLocation()).GetSafeNormal2D();
		tmpDir.Z = 0.0f;
		tmpDir.Normalize();
	}

	// 모션워핑 기능 관련 정보를 입력했으면 유효한지 확인하고 모션워핑 타깃 설정을 함
	if (MotionWarpInfo.IsUseMotionWarping == true)
	{
		// 여기서는 Loc만 사용함
		if (MotionWarpInfo.IsWarpTargetIsActor == false && MotionWarpInfo.IsWarpTargetIsLoction == true)
		{
			FVector tmpLoc = OwnerComp.GetBlackboardComponent()->GetValueAsVector(MotionWarpInfo.BBKey.SelectedKeyName);
			if (tmpLoc != FVector::ZeroVector)
			{
				OwnerActor->SetMotionWarpingLoc(tmpLoc, MotionWarpInfo.Offset);
			}
		}
	}

	// 왼쪽 오른쪽 판단
	float CrossResult = FVector::CrossProduct(OwnerForward, tmpDir).Z;
	if (CrossResult > 0.0f && AM_SideWalk_L != nullptr)
	{
		if (IsPrintDebug == true)
		{
			if (GEngine != nullptr) GEngine->AddOnScreenDebugMessage(-1, 2, FColor::Red, TEXT("BTT_MonsterPlaySandevistan::ExecuteTask(): Left Walk"));
		}


		if (EMonsterState != EENEMY_STATE::NONE) OwnerActor->SetState(EMonsterState);
		float tmpAnimLength = OwnerActor->MyPlayAnimMontage(AM_SideWalk_L, PlayRate);

		// 델리게이트 충돌 방지(개별 애니메이션 델리게이트 등록)
		FOnMontageEnded EndDelegate;
		EndDelegate.BindUObject(this, &UBTT_MonsterPlaySandevistan::OnMontageFinished);
		tmpAnimInstance->Montage_SetEndDelegate(EndDelegate, AM_SideWalk_L);

		return EBTNodeResult::InProgress;
	}
	else if(CrossResult <= 0.0f && AM_SideWalk_R != nullptr)
	{
		if (IsPrintDebug == true)
		{
			if (GEngine != nullptr) GEngine->AddOnScreenDebugMessage(-1, 2, FColor::Red, TEXT("BTT_MonsterPlaySandevistan::ExecuteTask(): Right Walk"));
		}
			

		if (EMonsterState != EENEMY_STATE::NONE) OwnerActor->SetState(EMonsterState);
		float tmpAnimLength = OwnerActor->MyPlayAnimMontage(AM_SideWalk_R, PlayRate);

		// 델리게이트 충돌 방지(개별 애니메이션 델리게이트 등록)
		FOnMontageEnded EndDelegate;
		EndDelegate.BindUObject(this, &UBTT_MonsterPlaySandevistan::OnMontageFinished);
		tmpAnimInstance->Montage_SetEndDelegate(EndDelegate, AM_SideWalk_R);

		return EBTNodeResult::InProgress;
	}
	else
	{
		return EBTNodeResult::Failed;
	}
}

void UBTT_MonsterPlaySandevistan::OnTaskFinished(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, EBTNodeResult::Type TaskResult)
{
	Super::OnTaskFinished(OwnerComp, NodeMemory, TaskResult);
}

EBTNodeResult::Type UBTT_MonsterPlaySandevistan::AbortTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	Super::AbortTask(OwnerComp, NodeMemory);


	return EBTNodeResult::Aborted;
}

void UBTT_MonsterPlaySandevistan::OnMontageFinished(UAnimMontage* Montage, bool bInterrupted)
{
	if (OwnerBT != nullptr)
	{
		if (bInterrupted == true) FinishLatentTask(*OwnerBT, EBTNodeResult::Failed);
		else FinishLatentTask(*OwnerBT, EBTNodeResult::Succeeded);
	}
}