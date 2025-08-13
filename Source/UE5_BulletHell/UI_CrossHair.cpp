#include "UI_CrossHair.h"

#include <Engine/Engine.h>
#include "PlayerCharacter.h"
#include "UObject/UObjectGlobals.h"
#include "UI_ImmediatelyReload.h"



void UUI_CrossHair::NativeConstruct()
{
	Super::NativeConstruct(); // 빨간줄 그어져도 문제 없음


	if (Owner == nullptr)
	{
		Owner = Cast<APlayerCharacter>(GetOwningPlayerPawn());
	}


	UI_ImmediatelyReload = Cast<UUI_ImmediatelyReload>(GetWidgetFromName(TEXT("BPUI_ImmediatelyReload")));
	if (IsValid(UI_ImmediatelyReload) == true) UI_ImmediatelyReload->SetVisibility(ESlateVisibility::Collapsed);
}

void UUI_CrossHair::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime); // 빨간줄 그어져도 문제 없음
}

APlayerCharacter* UUI_CrossHair::GetOwnerVar()
{
	if (Owner == nullptr)
	{
		Owner = Cast<APlayerCharacter>(GetOwningPlayerPawn());
	}

	return Owner;
}

void UUI_CrossHair::InitUI()
{
	InitUI_BPCall();
}

void UUI_CrossHair::ChangeCrossHairImage_OutLine(const FString& _ImagePath)
{
	UTexture2D* tmpImage = Cast<UTexture2D>(StaticLoadObject(UTexture2D::StaticClass(), nullptr, *_ImagePath));

	ChangeCrossHairImage_OutLine_BPCall(tmpImage);
}

void UUI_CrossHair::ChangeCrossHairImage_Dot(const FString& _ImagePath)
{
	UTexture2D* tmpImage = Cast<UTexture2D>(StaticLoadObject(UTexture2D::StaticClass(), nullptr, *_ImagePath));

	ChangeCrossHairImage_Dot_BPCall(tmpImage);
}

void UUI_CrossHair::ChangeAmmoInfo(int _MaxAmmo, int _CurAmmo)
{
	ChangeAmmoInfo_BPCall(_MaxAmmo, _CurAmmo);
}

void UUI_CrossHair::PlayAnim_SmoothOpacityCrossHair(bool _IsVisible)
{
	PlayAnim_SmoothOpacityCrossHair_BPCall(_IsVisible);
}

void UUI_CrossHair::PlayAnim_MoveCrossHair(EUMGSequencePlayMode::Type _PlayMode)
{
	PlayAnim_MoveCrossHair_BPCall(_PlayMode);
}

void UUI_CrossHair::SetBulletMagazineInfo(int _MaxAmmo, int _CurAmmo)
{
	SetBulletMagazineInfo_BPCall(_MaxAmmo, _CurAmmo);
}

void UUI_CrossHair::SetBulletMagazineIndexInfo(int _Index, bool _IsUsedBullet)
{
	SetBulletMagazineIndexInfo_BPCall(_Index, _IsUsedBullet);
}

void UUI_CrossHair::ReloadAllBullets()
{
	ReloadAllBullets_BPCall();
}

UUI_ImmediatelyReload* UUI_CrossHair::GetUI_ImmediatelyReload()
{
	if (IsValid(UI_ImmediatelyReload) == true)	return UI_ImmediatelyReload;

	return nullptr;
}
