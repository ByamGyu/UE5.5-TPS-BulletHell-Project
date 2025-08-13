#include "UI_BossHPBar.h"
#include "Enemy_Boss_Final.h"



void UUI_BossHPBar::NativeConstruct()
{
	Super::NativeConstruct(); // 빨간줄 그어져도 문제 없음
}

void UUI_BossHPBar::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime); // 빨간줄 그어져도 문제 없음
}

void UUI_BossHPBar::InitInfos()
{
	InitInfos_BPCall();
}

void UUI_BossHPBar::SetTBBossName(FName _BossName)
{
	SetTBBossName_BPCall(_BossName);
}

void UUI_BossHPBar::PlayAnim_AllPadeInOut(bool _IsPadeIn)
{
	PlayAnim_AllPadeInOut_BPCall(_IsPadeIn);
}

void UUI_BossHPBar::PlayAnim_PhaseFinish_Shaking(int _FinishedPhaseNum)
{
	PlayAnim_PhaseFinish_Shaking_BPCall(_FinishedPhaseNum);
}

void UUI_BossHPBar::SetHPBar_Ratio(float _Percent)
{
	SetHPBar_Ratio_BPCall(_Percent);
}
