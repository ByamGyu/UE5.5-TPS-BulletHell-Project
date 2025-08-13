#include "UI_PlayerHPBar.h"

#include "Components/ProgressBar.h"
#include <Engine/Engine.h>
#include "PlayerCharacter.h"
#include "UI_BossHPBar.h"



void UUI_PlayerHPBar::NativeConstruct()
{
	Super::NativeConstruct(); // 빨간줄 그어져도 문제 없음


	if (Owner == nullptr)
	{
		Owner = Cast<APlayerCharacter>(GetOwningPlayerPawn());
	}
}

void UUI_PlayerHPBar::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime); // 빨간줄 그어져도 문제 없음
}

APlayerCharacter* UUI_PlayerHPBar::GetOwnerVar()
{
	if (Owner == nullptr)
	{
		Owner = Cast<APlayerCharacter>(GetOwningPlayerPawn());
	}

	return Owner;
}

void UUI_PlayerHPBar::InitUI()
{
	InitUI_BPCall();
}

void UUI_PlayerHPBar::SetHPBarRatio(float _HPBarRatio)
{
	//if (GEngine != nullptr) GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Red, TEXT("UI_PlayerHPBar::SetHPBarRatio: C++ Call Success"));

	SetHPBarRatio_BPCall(_HPBarRatio);
}

void UUI_PlayerHPBar::PlayAnim_HPBarGasping(bool _IsPlayAnim, EUMGSequencePlayMode::Type _PlayMode)
{
	//if (GEngine != nullptr) GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Red, TEXT("UI_PlayerHPBar::PlayAnim_HPBarGasping: C++ Call Success"));

	PlayAnim_HPBarGasping_BPCall(_IsPlayAnim, _PlayMode);
}

void UUI_PlayerHPBar::PlayAnim_HPBarSmoothOpacity(bool _IsVisible)
{
	//if (GEngine != nullptr) GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Red, TEXT("UI_PlayerHPBar::PlayAnim_HPBarSmoothOpacity: C++ Call Success"));

	PlayAnim_HPBarSmoothOpacity_BPCall(_IsVisible);
}
