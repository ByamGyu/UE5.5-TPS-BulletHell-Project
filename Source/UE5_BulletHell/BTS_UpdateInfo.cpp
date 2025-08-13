#include "BTS_UpdateInfo.h"

#include "AIC_Base.h"
#include "AllMonsterBase.h"
#include "BehaviorTree/BlackboardComponent.h"


UBTS_UpdateInfo::UBTS_UpdateInfo()
{
	NodeName = TEXT("BTS_UpdateInfo");
	Interval = 0.01f;
	RandomDeviation = 0.0f;
}

void UBTS_UpdateInfo::TickNode(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds)
{
	Super::TickNode(OwnerComp, NodeMemory, DeltaSeconds);


	auto ControllingPawn = Cast<AAllMonsterBase>(OwnerComp.GetAIOwner()->GetPawn());
	if (ControllingPawn == nullptr)
	{
		if(GEngine != nullptr) GEngine->AddOnScreenDebugMessage(-1, 1, FColor::Red, TEXT("BTS_UpdateInfo:: Owner is nullptr"));
		return;
	}

	// 업데이트할 BB 정보들
	if (OwnerComp.GetBlackboardComponent() != nullptr)
	{
		auto BB = OwnerComp.GetBlackboardComponent();
		if (BB == nullptr) return;


		// 업데이트할 정보들 변수에 저장해놓기
		bool tmpIsActive = ControllingPawn->GetIsActive();
		EENEMY_STATE tmpCurState = ControllingPawn->GetState();

		// BB에 있는 변수 중 ""가 있나 확인하고 반영하기
		// IsActiveKey
		FBlackboard::FKey BBKey_IsActive = BB->GetKeyID("IsActive");
		if (BB->IsValidKey(BBKey_IsActive))
		{
			OwnerComp.GetBlackboardComponent()->SetValueAsBool(AAIC_Base::IsActiveKey, tmpIsActive);
		}

		FBlackboard::FKey BBKey_CurState = BB->GetKeyID("CurState");
		if (BB->IsValidKey(BBKey_CurState))
		{
			OwnerComp.GetBlackboardComponent()->SetValueAsEnum(AAIC_Base::CurStateKey, (uint8)tmpCurState);
		}
	}
	else if(GEngine != nullptr) GEngine->AddOnScreenDebugMessage(-1, 1, FColor::Red, TEXT("BTS_UpdateInfo:: BB is nullptr"));
}
