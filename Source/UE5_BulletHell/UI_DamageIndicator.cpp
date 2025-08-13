#include "UI_DamageIndicator.h"

#include <Engine/Engine.h>
#include <Components/TextBlock.h>



void UUI_DamageIndicator::NativeConstruct()
{
	Super::NativeConstruct(); // 빨간줄 그어져도 문제 없음
}

void UUI_DamageIndicator::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime); // 빨간줄 그어져도 문제 없음
}

void UUI_DamageIndicator::SetDamage(int _Value)
{
	if (_Value < 0) _Value = 0;

	SetDamage_BPCall(_Value);
}

void UUI_DamageIndicator::PlayAnim_MoveText(EUMGSequencePlayMode::Type _PlayMode)
{
	PlayAnim_MoveText_BPCall(_PlayMode);
}
