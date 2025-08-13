#include "UI_BuffLists.h"
#include <Engine/Engine.h>
#include "PlayerCharacter.h"
#include "AC_AllBuffBase.h"



void UUI_BuffLists::NativeConstruct()
{
	Super::NativeConstruct(); // 빨간줄 그어져도 문제 없음


	if (OwnerCharacter == nullptr)
	{
		OwnerCharacter = Cast<APlayerCharacter>(GetOwningPlayerPawn());
	}
}

void UUI_BuffLists::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime); // 빨간줄 그어져도 문제 없음
}

APlayerCharacter* UUI_BuffLists::GetOwnerCharacterVar()
{
	if (OwnerCharacter == nullptr)
	{
		OwnerCharacter = Cast<APlayerCharacter>(GetOwningPlayerPawn());
	}

	return OwnerCharacter;
}

void UUI_BuffLists::InitUI()
{
	InitUI_BPCall();
}

void UUI_BuffLists::AddBuffInfo(EBUFFTYPE _BuffType, float _BuffValue, bool _IsBuff, UAC_AllBuffBase* _Maker)
{
	AddBuffInfo_BPCall(_BuffType, _BuffValue, _IsBuff, _Maker);
}

void UUI_BuffLists::DeleteBuffInfo()
{
	DeleteBuffInfo_BPCall();
}
