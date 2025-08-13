#include "UI_PlayerHUD.h"

#include "UI_PlayerHPBar.h"
#include "UI_CrossHair.h"
#include "UI_BossHPBar.h"
#include "UI_BuffLists.h"
#include "UI_BuffDetailInfo.h"
#include "UI_PlayerScore.h"
#include "UI_GameOverAndCountDown.h"
#include "UI_ImmediatelyReload.h"
#include "UI_Thanksforwatching.h"
#include "AC_AllBuffBase.h"



void UUI_PlayerHUD::NativeConstruct()
{
	Super::NativeConstruct(); // 빨간줄 그어져도 문제 없음


	// 혹시 모르니까 BP에서도 함수 만들어서 이중 체크 하기
	UI_PlayerHPBar = Cast<UUI_PlayerHPBar>(GetWidgetFromName(TEXT("BPUI_PlayerHPBar")));
	UI_PlayerCrossHair = Cast<UUI_CrossHair>(GetWidgetFromName(TEXT("BPUI_PlayerCrossHair")));
	UI_BossHPBar = Cast<UUI_BossHPBar>(GetWidgetFromName(TEXT("BPUI_BossHPBar")));
	UI_BuffLists = Cast<UUI_BuffLists>(GetWidgetFromName(TEXT("BPUI_BuffLists")));
	UI_PlayerScore = Cast<UUI_PlayerScore>(GetWidgetFromName(TEXT("BPUI_PlayerScore")));
	UI_GameOverAndCountDown = Cast<UUI_GameOverAndCountDown>(GetWidgetFromName(TEXT("BPUI_GameOverAndCountDown")));
	UI_Thanksforwatching = Cast<UUI_Thanksforwatching>(GetWidgetFromName(TEXT("BPUI_Thanksforwatching")));

	// 보스 체력바는 처음에 안보이게
	if (UI_BossHPBar != nullptr)
	{
		UI_BossHPBar->SetVisibility(ESlateVisibility::Collapsed);
	}

	// 버프 목록 처음에 안보이게
	if (UI_BuffLists != nullptr)
	{
		UI_BuffLists->SetVisibility(ESlateVisibility::HitTestInvisible);
	}

	if (UI_Thanksforwatching != nullptr)
	{
		UI_Thanksforwatching->SetVisibility(ESlateVisibility::Collapsed);
	}
}

void UUI_PlayerHUD::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime); // 빨간줄 그어져도 문제 없음
}

UUI_PlayerHPBar* UUI_PlayerHUD::GetUI_PlayerHPBar()
{
	if (IsValid(UI_PlayerHPBar) == true) return UI_PlayerHPBar;

	return nullptr;
}

UUI_CrossHair* UUI_PlayerHUD::GetUI_PlayerCrossHair()
{
	if (IsValid(UI_PlayerCrossHair) == true) return UI_PlayerCrossHair;

	return nullptr;
}

UUI_BossHPBar* UUI_PlayerHUD::GetUI_BossHPBar()
{
	if (IsValid(UI_BossHPBar) == true) return UI_BossHPBar;

	return nullptr;
}

UUI_BuffLists* UUI_PlayerHUD::GetUI_BuffLists()
{
	if (IsValid(UI_BuffLists) == true) return UI_BuffLists;

	return nullptr;
}

UUI_PlayerScore* UUI_PlayerHUD::GetUI_PlayerScore()
{
	if (IsValid(UI_PlayerScore) == true) return UI_PlayerScore;

	return nullptr;
}

UUI_GameOverAndCountDown* UUI_PlayerHUD::GetUI_GameOverAndCountDown()
{
	if (IsValid(UI_GameOverAndCountDown) == true) return UI_GameOverAndCountDown;

	return nullptr;
}

void UUI_PlayerHUD::UIPlayerHUD_PlayAnimSmootOpacity(bool _IsVisible, float _PlayRate)
{
	UIPlayerHUD_PlayAnimSmootOpacity_BPCall(_IsVisible, _PlayRate);
}

void UUI_PlayerHUD::UIHPBar_UpdateHPBar(float _Ratio)
{
	if (UI_PlayerHPBar == nullptr)
	{
		UI_PlayerHPBar = Cast<UUI_PlayerHPBar>(GetWidgetFromName(TEXT("BPUI_PlayerHPBar")));
		if (UI_PlayerHPBar == nullptr) return;
	}


	if (_Ratio < 0.0f) _Ratio = 0.0f;

	UI_PlayerHPBar->SetHPBarRatio(_Ratio);
}

void UUI_PlayerHUD::UIHPBar_PlayAnim_HPBarGasping(bool _IsPlayAnim, EUMGSequencePlayMode::Type _PlayMode)
{
	if (UI_PlayerHPBar == nullptr)
	{
		UI_PlayerHPBar = Cast<UUI_PlayerHPBar>(GetWidgetFromName(TEXT("BPUI_PlayerHPBar")));
		if (UI_PlayerHPBar == nullptr) return;
	}

	UI_PlayerHPBar->PlayAnim_HPBarGasping(_IsPlayAnim, _PlayMode);
}

void UUI_PlayerHUD::UICrossHair_SetWeaponCrossHair_OutLine(const FString& _ImagePath)
{
	if (UI_PlayerCrossHair == nullptr)
	{
		UI_PlayerCrossHair = Cast<UUI_CrossHair>(GetWidgetFromName(TEXT("BPUI_PlayerCrossHair")));
		if (UI_PlayerCrossHair == nullptr) return;
	}

	UI_PlayerCrossHair->ChangeCrossHairImage_OutLine(_ImagePath);
}

void UUI_PlayerHUD::UICrossHair_SetWeaponCrossHair_Dot(const FString& _ImagePath)
{
	if (UI_PlayerCrossHair == nullptr)
	{
		UI_PlayerCrossHair = Cast<UUI_CrossHair>(GetWidgetFromName(TEXT("BPUI_PlayerCrossHair")));
		if (UI_PlayerCrossHair == nullptr) return;
	}

	UI_PlayerCrossHair->ChangeCrossHairImage_Dot(_ImagePath);
}

void UUI_PlayerHUD::UICrossHair_SetWeaponInfo(int _MaxAmmo, int _CurAmmo)
{
	if (UI_PlayerCrossHair == nullptr)
	{
		UI_PlayerCrossHair = Cast<UUI_CrossHair>(GetWidgetFromName(TEXT("BPUI_PlayerCrossHair")));
		if (UI_PlayerCrossHair == nullptr) return;
	}

	UI_PlayerCrossHair->ChangeAmmoInfo(_MaxAmmo, _CurAmmo);
}

void UUI_PlayerHUD::UICrossHair_PlayAnimCrossHairMove(EUMGSequencePlayMode::Type _PlayMode)
{
	if (UI_PlayerCrossHair == nullptr)
	{
		UI_PlayerCrossHair = Cast<UUI_CrossHair>(GetWidgetFromName(TEXT("BPUI_PlayerCrossHair")));
		if (UI_PlayerCrossHair == nullptr) return;
	}

	UI_PlayerCrossHair->PlayAnim_MoveCrossHair(_PlayMode);
}

void UUI_PlayerHUD::UICrossHair_SetBulletMagazineInfo(int _MaxAmmo, int _CurAmmo)
{
	if (UI_PlayerCrossHair == nullptr)
	{
		UI_PlayerCrossHair = Cast<UUI_CrossHair>(GetWidgetFromName(TEXT("BPUI_PlayerCrossHair")));
		if (UI_PlayerCrossHair == nullptr) return;
	}

	UI_PlayerCrossHair->SetBulletMagazineInfo(_MaxAmmo, _CurAmmo);
}

void UUI_PlayerHUD::UICrossHair_SetBulletMagazineIndexInfo(int _Index, bool _IsUsedBullet)
{
	if (UI_PlayerCrossHair == nullptr)
	{
		UI_PlayerCrossHair = Cast<UUI_CrossHair>(GetWidgetFromName(TEXT("BPUI_PlayerCrossHair")));
		if (UI_PlayerCrossHair == nullptr) return;
	}
	
	UI_PlayerCrossHair->SetBulletMagazineIndexInfo(_Index, _IsUsedBullet);
}

void UUI_PlayerHUD::UICrossHair_ReloadAllBullets()
{
	if (UI_PlayerCrossHair == nullptr)
	{
		UI_PlayerCrossHair = Cast<UUI_CrossHair>(GetWidgetFromName(TEXT("BPUI_PlayerCrossHair")));
		if (UI_PlayerCrossHair == nullptr) return;
	}

	UI_PlayerCrossHair->ReloadAllBullets();
}

void UUI_PlayerHUD::UIImmediatelyReload_SetVisibility(ESlateVisibility _ESlateVisibility)
{
	UUI_ImmediatelyReload* tmpUI = UI_PlayerCrossHair->GetUI_ImmediatelyReload();
	if (IsValid(tmpUI) == true)
	{
		tmpUI->SetVisibility(_ESlateVisibility);
	}
}

bool UUI_PlayerHUD::UIImmediatelyReload_CheckReloadSuccess()
{
	UUI_ImmediatelyReload* tmpUI = UI_PlayerCrossHair->GetUI_ImmediatelyReload();
	if (IsValid(tmpUI) == true)
	{
		return tmpUI->CheckReloadSuccess();
	}

	return false;
}

void UUI_PlayerHUD::UIImmediatelyReload_RunProgressBarFillUp()
{
	UUI_ImmediatelyReload* tmpUI = UI_PlayerCrossHair->GetUI_ImmediatelyReload();
	if (IsValid(tmpUI) == true)
	{
		tmpUI->RunProgressBarFillUp();
	}
}

void UUI_PlayerHUD::UIImmediatelyReload_PlayAnim_SmoothOpacity(bool _IsVisible, float _PlayRate)
{
	UUI_ImmediatelyReload* tmpUI = UI_PlayerCrossHair->GetUI_ImmediatelyReload();
	if (IsValid(tmpUI) == true)
	{
		tmpUI->PlayAnim_SmoothOpacity(_IsVisible, _PlayRate);
	}
}

bool UUI_PlayerHUD::UIImmediatelyReload_GetCanControl()
{
	UUI_ImmediatelyReload* tmpUI = UI_PlayerCrossHair->GetUI_ImmediatelyReload();
	if (IsValid(tmpUI) == true)
	{
		return tmpUI->GetCanControl();
	}

	return false;
}

void UUI_PlayerHUD::UIImmediatelyReload_SetCanControl(bool _Value)
{
	UUI_ImmediatelyReload* tmpUI = UI_PlayerCrossHair->GetUI_ImmediatelyReload();
	if (IsValid(tmpUI) == true)
	{
		tmpUI->SetCanControl(_Value);
	}
}

float UUI_PlayerHUD::UIImmediatelyReload_GetRatioAddValue()
{
	UUI_ImmediatelyReload* tmpUI = UI_PlayerCrossHair->GetUI_ImmediatelyReload();
	if (IsValid(tmpUI) == true)
	{
		return tmpUI->GetRatioAddValue();
	}


	return false;
}

void UUI_PlayerHUD::UIImmediatelyReload_SetRatioAddValue(float _Value)
{
	UUI_ImmediatelyReload* tmpUI = UI_PlayerCrossHair->GetUI_ImmediatelyReload();
	if (IsValid(tmpUI) == true)
	{
		tmpUI->SetRatioAddValue(_Value);
	}
}

float UUI_PlayerHUD::UIImeediatelyReload_GetTimerRepeatTime()
{
	UUI_ImmediatelyReload* tmpUI = UI_PlayerCrossHair->GetUI_ImmediatelyReload();
	if (IsValid(tmpUI) == true)
	{
		return tmpUI->GetTimerRepeatTime();
	}

	return -1.0f;
}

void UUI_PlayerHUD::UIImmediatelyReload_ChangeAllColor(FLinearColor _Color)
{
	UUI_ImmediatelyReload* tmpUI = UI_PlayerCrossHair->GetUI_ImmediatelyReload();
	if (IsValid(tmpUI) == true)
	{
		tmpUI->ChangeAllColor(_Color);
	}
}

void UUI_PlayerHUD::UIImmediatelyReload_SetIsSuccess(bool _Value)
{
	UUI_ImmediatelyReload* tmpUI = UI_PlayerCrossHair->GetUI_ImmediatelyReload();
	if (IsValid(tmpUI) == true)
	{
		tmpUI->SetIsSuccess(_Value);
	}
}

void UUI_PlayerHUD::UIImmediatelyReload_SetProgressBarRatio(float _Value)
{
	UUI_ImmediatelyReload* tmpUI = UI_PlayerCrossHair->GetUI_ImmediatelyReload();
	if (IsValid(tmpUI) == true)
	{
		tmpUI->SetProgressBarRatio(_Value);
	}
}

FLinearColor UUI_PlayerHUD::UIImmediatelyReload_GetSuccessColor()
{
	UUI_ImmediatelyReload* tmpUI = UI_PlayerCrossHair->GetUI_ImmediatelyReload();
	if (IsValid(tmpUI) == true)
	{
		return tmpUI->GetSuccessColor();
	}

	return FLinearColor::White;
}

FLinearColor UUI_PlayerHUD::UIImmediatelyReload_GetFailColor()
{
	UUI_ImmediatelyReload* tmpUI = UI_PlayerCrossHair->GetUI_ImmediatelyReload();
	if (IsValid(tmpUI) == true)
	{
		return tmpUI->GetFailColor();
	}

	return FLinearColor::White;
}

FLinearColor UUI_PlayerHUD::UIImmediatelyReload_GetIdleColor()
{
	UUI_ImmediatelyReload* tmpUI = UI_PlayerCrossHair->GetUI_ImmediatelyReload();
	if (IsValid(tmpUI) == true)
	{
		return tmpUI->GetIdleColor();
	}

	return FLinearColor::White;
}

void UUI_PlayerHUD::UIBossHPBar_SetVisibility(ESlateVisibility _Visibility)
{
	if (UI_BossHPBar == nullptr)
	{
		UI_BossHPBar = Cast<UUI_BossHPBar>(GetWidgetFromName(TEXT("BPUI_BossHPBar")));
		if (UI_BossHPBar == nullptr) return;
	}

	UI_BossHPBar->SetVisibility(_Visibility);
}

void UUI_PlayerHUD::UIBossHPBar_InitInfos()
{
	if (UI_BossHPBar == nullptr)
	{
		UI_BossHPBar = Cast<UUI_BossHPBar>(GetWidgetFromName(TEXT("BPUI_BossHPBar")));
		if (UI_BossHPBar == nullptr) return;
	}

	UI_BossHPBar->InitInfos();
}

void UUI_PlayerHUD::UIBossHPBar_SetTBBossName(FName _BossName)
{
	if (UI_BossHPBar == nullptr)
	{
		UI_BossHPBar = Cast<UUI_BossHPBar>(GetWidgetFromName(TEXT("BPUI_BossHPBar")));
		if (UI_BossHPBar == nullptr) return;
	}

	UI_BossHPBar->SetTBBossName(_BossName);
}

void UUI_PlayerHUD::UIBossHPBar_PlayAnim_AllPadeInOut(bool _IsPadeIn)
{
	if (UI_BossHPBar == nullptr)
	{
		UI_BossHPBar = Cast<UUI_BossHPBar>(GetWidgetFromName(TEXT("BPUI_BossHPBar")));
		if (UI_BossHPBar == nullptr) return;
	}

	UI_BossHPBar->PlayAnim_AllPadeInOut(_IsPadeIn);
}

void UUI_PlayerHUD::UIBossHPBar_PlayAnim_PhaseFinish_Shaking(int _FinishPhaseNum)
{
	if (UI_BossHPBar == nullptr)
	{
		UI_BossHPBar = Cast<UUI_BossHPBar>(GetWidgetFromName(TEXT("BPUI_BossHPBar")));
		if (UI_BossHPBar == nullptr) return;
	}

	UI_BossHPBar->PlayAnim_PhaseFinish_Shaking(_FinishPhaseNum);
}

void UUI_PlayerHUD::UIBossHPBar_SetHPBar_Ratio(float _Percent)
{
	if (UI_BossHPBar == nullptr)
	{
		UI_BossHPBar = Cast<UUI_BossHPBar>(GetWidgetFromName(TEXT("BPUI_BossHPBar")));
		if (UI_BossHPBar == nullptr) return;
	}

	UI_BossHPBar->SetHPBar_Ratio(_Percent);
}

void UUI_PlayerHUD::UIBuffLists_SetVisibility(ESlateVisibility _Visibility)
{
	if (UI_BuffLists == nullptr)
	{
		UI_BuffLists = Cast<UUI_BuffLists>(GetWidgetFromName(TEXT("BPUI_BuffLists")));
		if (UI_BuffLists == nullptr) return;
	}

	UI_BuffLists->SetVisibility(_Visibility);
}

void UUI_PlayerHUD::UIBuffLists_AddBuffInfo(EBUFFTYPE _BuffType, float _BuffValue, bool _IsBuff, UAC_AllBuffBase* _Maker)
{
	if (UI_BuffLists == nullptr)
	{
		UI_BuffLists = Cast<UUI_BuffLists>(GetWidgetFromName(TEXT("BPUI_BuffLists")));
		if (UI_BuffLists == nullptr) return;
	}

	UI_BuffLists->AddBuffInfo(_BuffType, _BuffValue , _IsBuff, _Maker);
}

void UUI_PlayerHUD::UIPlayerScore_SetScoreText(int32 _Value)
{
	if (IsValid(UI_PlayerScore) == false)
	{
		UI_PlayerScore = Cast<UUI_PlayerScore>(GetWidgetFromName(TEXT("BPUI_PlayerScore")));
		if (IsValid(UI_PlayerScore) == false) return;
	}

	UI_PlayerScore->SetScoreText(_Value);
}

void UUI_PlayerHUD::UIPlayerScore_PlayAnim_SmoothOpacity(bool _IsVisible)
{
	if (IsValid(UI_PlayerScore) == false)
	{
		UI_PlayerScore = Cast<UUI_PlayerScore>(GetWidgetFromName(TEXT("BPUI_PlayerScore")));
		if (IsValid(UI_PlayerScore) == false) return;
	}

	UI_PlayerScore->PlayAnim_SmoothOpacity(_IsVisible);
}

void UUI_PlayerHUD::UIPlayerScore_PlayAnim_AddScore(bool _IsIncrease)
{
	if (IsValid(UI_PlayerScore) == false)
	{
		UI_PlayerScore = Cast<UUI_PlayerScore>(GetWidgetFromName(TEXT("BPUI_PlayerScore")));
		if (IsValid(UI_PlayerScore) == false) return;
	}

	UI_PlayerScore->PlayAnim_AddScore(_IsIncrease);
}

void UUI_PlayerHUD::UIGameOverAndCountDown_SetVisibility(bool _IsVisible)
{
	if (IsValid(UI_GameOverAndCountDown) == false)
	{
		UI_GameOverAndCountDown = Cast<UUI_GameOverAndCountDown>(GetWidgetFromName(TEXT("BPUI_GameOverAndCountDown")));
		if (IsValid(UI_GameOverAndCountDown) == false) return;
	}

	if (_IsVisible == true)
	{
		UI_GameOverAndCountDown->SetVisibility(ESlateVisibility::Visible);
	}
	else
	{
		UI_GameOverAndCountDown->SetVisibility(ESlateVisibility::Collapsed);
	}
}

void UUI_PlayerHUD::UIGameOverAndCountDown_SetTimerText(int _Value)
{
	if (IsValid(UI_GameOverAndCountDown) == false)
	{
		UI_GameOverAndCountDown = Cast<UUI_GameOverAndCountDown>(GetWidgetFromName(TEXT("BPUI_GameOverAndCountDown")));
		if (IsValid(UI_GameOverAndCountDown) == false) return;
	}

	UI_GameOverAndCountDown->SetCountDownText(_Value);
}

void UUI_PlayerHUD::UIGameOverAndCountDown_PlayAnim_SmoothOpacity(bool _IsVisible, float _PlayRate)
{
	if (IsValid(UI_GameOverAndCountDown) == false)
	{
		UI_GameOverAndCountDown = Cast<UUI_GameOverAndCountDown>(GetWidgetFromName(TEXT("BPUI_GameOverAndCountDown")));
		if (IsValid(UI_GameOverAndCountDown) == false) return;
	}

	UI_GameOverAndCountDown->PlayAnim_SmoothOpacity(_IsVisible, _PlayRate);
}

void UUI_PlayerHUD::UIGameOverAndCountDown_PlayAnim_CountDown()
{
	if (IsValid(UI_GameOverAndCountDown) == false)
	{
		UI_GameOverAndCountDown = Cast<UUI_GameOverAndCountDown>(GetWidgetFromName(TEXT("BPUI_GameOverAndCountDown")));
		if (IsValid(UI_GameOverAndCountDown) == false) return;
	}

	UI_GameOverAndCountDown->PlayAnim_CountDown();
}

void UUI_PlayerHUD::UIThanksforwatching_PlayAnim_SmoothVisibility()
{
	if (IsValid(UI_Thanksforwatching) == false)
	{
		UI_Thanksforwatching = Cast<UUI_Thanksforwatching>(GetWidgetFromName(TEXT("BPUI_Thanksforwatching")));
		if (IsValid(UI_Thanksforwatching) == false) return;
	}

	UI_Thanksforwatching->SetVisibility(ESlateVisibility::HitTestInvisible);
	UI_Thanksforwatching->PlayAnim_SmoothVisibility();
}