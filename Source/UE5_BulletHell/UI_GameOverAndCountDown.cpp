#include "UI_GameOverAndCountDown.h"
#include "PlayerCharacter.h"



void UUI_GameOverAndCountDown::NativeConstruct()
{
	Super::NativeConstruct();


	if (IsValid(OwnerCharacter) == false)
	{
		OwnerCharacter = Cast<APlayerCharacter>(GetOwningPlayerPawn());
	}
}

void UUI_GameOverAndCountDown::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);
}

APlayerCharacter* UUI_GameOverAndCountDown::GetOwnerVar()
{
	return OwnerCharacter;
}

void UUI_GameOverAndCountDown::SetCountDownText(int _Value)
{
	CountDownVar = _Value;


	SetCountDownText_BPCall(_Value);
}

void UUI_GameOverAndCountDown::StartCountDown()
{
	StartCountDown_BPCall();
}

void UUI_GameOverAndCountDown::PlayAnim_SmoothOpacity(bool _IsVisible, float _PlayRate)
{
	PlayAnim_SmoothOpacity_BPCall(_IsVisible, _PlayRate);
}

void UUI_GameOverAndCountDown::PlayAnim_CountDown()
{
	PlayAnim_CountDown_BPCall();
}

void UUI_GameOverAndCountDown::PlayAnim_LowHealthOpacity()
{
	PlayAnim_LowHealthOpacity_BPCall();
}

void UUI_GameOverAndCountDown::PlayAnim_HeartBeat()
{
	PlayAnim_HeartBeat_BPCall();
}