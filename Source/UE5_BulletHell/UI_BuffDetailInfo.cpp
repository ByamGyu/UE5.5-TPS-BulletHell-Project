#include "UI_BuffDetailInfo.h"
#include <Engine/Engine.h>
#include "PlayerCharacter.h"



void UUI_BuffDetailInfo::NativeConstruct()
{
	Super::NativeConstruct(); // 빨간줄 그어져도 문제 없음


	if (OwnerCharacter == nullptr)
	{
		OwnerCharacter = Cast<APlayerCharacter>(GetOwningPlayerPawn());
	}
}

void UUI_BuffDetailInfo::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime); // 빨간줄 그어져도 문제 없음
}

void UUI_BuffDetailInfo::SetOwnerAC(UAC_AllBuffBase* _OwnerAC)
{
	if (_OwnerAC != nullptr) OwnerAC = _OwnerAC;
}

APlayerCharacter* UUI_BuffDetailInfo::GetOwnerCharacterVar()
{
	if (OwnerCharacter == nullptr)
	{
		OwnerCharacter = Cast<APlayerCharacter>(GetOwningPlayerPawn());
	}

	return OwnerCharacter;
}

void UUI_BuffDetailInfo::InitUI()
{
	InitUI_BPCall();
}

void UUI_BuffDetailInfo::ChangeBuffImage(const FString& _ImagePath)
{
	UTexture2D* tmpImage = Cast<UTexture2D>(StaticLoadObject(UTexture2D::StaticClass(), nullptr, *_ImagePath));

	ChangeBuffImage_BPCall(tmpImage);
}

void UUI_BuffDetailInfo::SetTextBlock(const FText& _BuffDescription)
{
	SetTextBlock_BPCall(_BuffDescription);
}

void UUI_BuffDetailInfo::SetImageColor(bool _IsBuff)
{
	// 화살표랑, 얇은 선 색상 변경

	SetImageColor_BPCall(_IsBuff);
}

void UUI_BuffDetailInfo::SetTextColor(bool _IsBuff)
{
	// 버프/디버프 간결한 설명 부분만 (타이머는 건들지 말 것)

	SetTextColor_BPCall(_IsBuff);
}

void UUI_BuffDetailInfo::PlayAnim_SmoothOpacity(bool _IsVisible)
{
	PlayAnim_SmoothOpacity_BPCall(_IsVisible);
}

void UUI_BuffDetailInfo::PlayAnim_Appear(bool _IsBuff)
{
	PlayAnim_Appear_BPCall(_IsBuff);
}
