#include "UI_MonsterHPBar.h"



void UUI_MonsterHPBar::NativeConstruct()
{
	Super::NativeConstruct(); // 빨간줄 그어져도 문제 없음
}

void UUI_MonsterHPBar::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime); // 빨간줄 그어져도 문제 없음
}

void UUI_MonsterHPBar::UpdateHPBar(float _CurRatio)
{
	UpdateHPBar_BPCall(_CurRatio);
}

void UUI_MonsterHPBar::PlayAnim_SmoothDecreaseHPBar(EUMGSequencePlayMode::Type _PlayMode)
{
	PlayAnim_SmoothDecreaseHPBar_BPCall(_PlayMode);
}

void UUI_MonsterHPBar::SetOwnerActor(AActor* _OwnerActor)
{
	if (_OwnerActor != nullptr)
	{
		OwnerActor = _OwnerActor;
	}
}

void UUI_MonsterHPBar::InitHPBar()
{
	InitHPBar_BPCall();
}
