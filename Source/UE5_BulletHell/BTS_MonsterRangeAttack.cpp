#include "BTS_MonsterRangeAttack.h"

#include "define.h"
#include "DrawDebugHelpers.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "AllMonsterBase.h"
#include "AIC_Base.h"
#include "PlayerCharacter.h"



UBTS_MonsterRangeAttack::UBTS_MonsterRangeAttack()
{
	NodeName = TEXT("BTS_MonsterRangeAttack");
	AnimationPlayRate = 1.0f;

	DebugInfo.IsDrawDebug = false;
	DebugInfo.DrawDebugTime = 1.0f;
	World = nullptr;
}

void UBTS_MonsterRangeAttack::TickNode(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds)
{
	Super::TickNode(OwnerComp, NodeMemory, DeltaSeconds);


	// Owner 및 World 확인
	Owner = Cast<AAllMonsterBase>(OwnerComp.GetAIOwner()->GetPawn());
	if (Owner != nullptr)
	{
		if (Owner->GetWorld() != nullptr)
		{
			World = Owner->GetWorld();
		}
		else
		{
			if (GEngine != nullptr) GEngine->AddOnScreenDebugMessage(-1, 1, FColor::Red, TEXT("UBTS_MonsterRangeAttack::TickNode: World is nullptr"));
			return;
		}
	}
	else
	{
		if (GEngine != nullptr) GEngine->AddOnScreenDebugMessage(-1, 1, FColor::Red, TEXT("UBTS_MonsterRangeAttack::TickNode: Owner is nullptr"));
		return;
	}

	// 애니메이션 개수 확인
	if (arr_AttackAnimations.Num() == 0)
	{
		if (GEngine != nullptr) GEngine->AddOnScreenDebugMessage(-1, 1, FColor::Red, TEXT("UBTS_MonsterRangeAttack::TickNode: Animation Num is 0"));
		return;
	}

	// Target이 있는지 확인
	if (IsValid(OwnerComp.GetBlackboardComponent()->GetValueAsObject("Target")))
	{
		Target = Cast<AActor>(OwnerComp.GetBlackboardComponent()->GetValueAsObject("Target"));
	}

	// 시야 체크 확인
	bool IsInEyeSight;
	if (IsCheckEyeSight == true)
	{
		IsInEyeSight = IsTargetIsInSight();

		if (IsInEyeSight == true)
		{
			Owner->SetState(EENEMY_STATE::ATTACK);
			PlayMonsterAnimation();
			return;
		}
		else
		{
			if (GEngine != nullptr) GEngine->AddOnScreenDebugMessage(-1, 1, FColor::Red, TEXT("UBTS_MonsterRangeAttack::TickNode: Not In Eye Sight"));
			return;
		}
	}
	else
	{
		// 애니메이션 실행
		Owner->SetState(EENEMY_STATE::ATTACK);
		PlayMonsterAnimation();
	}
}

bool UBTS_MonsterRangeAttack::IsTargetIsInSight()
{
	if (Target == nullptr ||
		World == nullptr
		) return false;


	FVector StartLoc = Owner->GetMesh()->GetSocketLocation("head");

	FHitResult HitResult;
	FCollisionQueryParams CollisionParams;
	CollisionParams.AddIgnoredActor(Owner);
	FVector EndLoc = Target->GetActorLocation();

	bool bHit = World->LineTraceSingleByChannel(
		HitResult,
		StartLoc,
		EndLoc,
		ECC_Visibility,
		CollisionParams
	);

	if (bHit == true)
	{
		APlayerCharacter* tmpPlayer = Cast<APlayerCharacter>(HitResult.GetActor());
		if (tmpPlayer != nullptr)
		{
			if (DebugInfo.IsDrawDebug == true)
			{
				DrawDebugLine(GetWorld(), 
					StartLoc, 
					EndLoc, 
					FColor::Red, 
					false, 
					DebugInfo.DrawDebugTime
				);
			}

			return true;
		}
		else
		{
			if (DebugInfo.IsDrawDebug == true)
			{
				DrawDebugLine(GetWorld(),
					StartLoc,
					EndLoc,
					FColor::Green,
					false,
					DebugInfo.DrawDebugTime
				);
			}
		}
	}
	else
	{
		if (DebugInfo.IsDrawDebug == true)
		{
			DrawDebugLine(GetWorld(),
				StartLoc,
				EndLoc,
				FColor::Green,
				false,
				DebugInfo.DrawDebugTime
			);
		}
	}


	return false;
}

void UBTS_MonsterRangeAttack::PlayMonsterAnimation()
{
	if (arr_AttackAnimations.Num() > 1)
	{
		int tmpMax = arr_AttackAnimations.Num() - 1;
		int tmpint = FMath::RandRange(0, tmpMax);

		Owner->SetState(EENEMY_STATE::ATTACK);
		Owner->MyPlayAnimMontage(arr_AttackAnimations[tmpint], AnimationPlayRate);
	}
	else
	{
		Owner->SetState(EENEMY_STATE::ATTACK);
		Owner->MyPlayAnimMontage(arr_AttackAnimations[0], AnimationPlayRate);
	}
}
