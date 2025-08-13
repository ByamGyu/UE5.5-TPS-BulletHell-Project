#include "AIC_Base.h"

// 이 클래스의 이름 변수와 BB의 변수를 연결
// 다른 코드에서 관련 값을 참조하기가 편하지만, 하드코딩으로 값을 변경해야 한다.
const FName AAIC_Base::IsActiveKey(TEXT("IsActive"));
const FName AAIC_Base::HomePosKey(TEXT("HomePos"));
const FName AAIC_Base::MoveLocKey(TEXT("MoveLoc"));
const FName AAIC_Base::EQSLocKey(TEXT("EQSLoc"));
const FName AAIC_Base::PatrolLocKey(TEXT("PatrolLoc"));
const FName AAIC_Base::TargetKey(TEXT("Target"));
const FName AAIC_Base::PercentKey(TEXT("Percent"));
const FName AAIC_Base::CurStateKey(TEXT("CurState"));
const FName AAIC_Base::CurPhaseKey(TEXT("CurPhase"));
const FName AAIC_Base::IsFocusTargetKey(TEXT("IsFocusTarget"));
const FName AAIC_Base::ObstacleKey(TEXT("Obstacle"));



AAIC_Base::AAIC_Base()
{

}

void AAIC_Base::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);
}

void AAIC_Base::OnUnPossess()
{
	Super::OnUnPossess();
}