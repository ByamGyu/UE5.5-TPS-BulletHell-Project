#include "UI_Thanksforwatching.h"



void UUI_Thanksforwatching::NativeConstruct()
{
	Super::NativeConstruct();
}

void UUI_Thanksforwatching::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);
}

void UUI_Thanksforwatching::PlayAnim_SmoothVisibility()
{
	PlayAnim_SmoothVisibility_BPCall();
}