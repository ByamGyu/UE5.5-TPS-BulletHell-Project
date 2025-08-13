#include "UI_PlayerScore.h"
#include "PlayerCharacter.h"



void UUI_PlayerScore::NativeConstruct()
{
	Super::NativeConstruct();


	if (IsValid(OwnerCharacter) == false)
	{
		OwnerCharacter = Cast<APlayerCharacter>(GetOwningPlayerPawn());
	}
}

void UUI_PlayerScore::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);
}

APlayerCharacter* UUI_PlayerScore::GetOwnerVar()
{
	if (IsValid(OwnerCharacter) == false)
	{
		OwnerCharacter = Cast<APlayerCharacter>(GetOwningPlayerPawn());
	}

	return OwnerCharacter;
}

void UUI_PlayerScore::InitUI()
{
	InitUI_BPCall();
}

void UUI_PlayerScore::SetScoreText(int32 _Value)
{
	SetScoreText_BPCall(_Value);
}

void UUI_PlayerScore::PlayAnim_SmoothOpacity(bool _IsVisible)
{
	PlayAnim_SmoothOpacity_BPCall(_IsVisible);
}

void UUI_PlayerScore::PlayAnim_AddScore(bool _IsIncrease)
{
	PlayAnim_AddScore_BPCall(_IsIncrease);
}
