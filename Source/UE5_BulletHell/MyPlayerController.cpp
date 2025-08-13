#include "MyPlayerController.h"
#include "AC_AllBuffBase.h"
#include "UI_PlayerHUD.h"



AMyPlayerController::AMyPlayerController()
{
	// 클래스 정보 저장
	static ConstructorHelpers::FClassFinder<UUserWidget> UI_HUD_Class(TEXT("/Game/MyFolder/UI/BP_UI_HUD"));
	if (UI_HUD_Class.Succeeded())
	{
		BPUI_HUD_Class = UI_HUD_Class.Class;
	}
}

void AMyPlayerController::BeginPlay()
{
	Super::BeginPlay();


	// HUD 화면에 띄우고 변수에 저장
	if (BPUI_HUD_Class != nullptr)
	{
		UI_HUD = CreateWidget<UUI_PlayerHUD>(this, BPUI_HUD_Class);
		if (UI_HUD != nullptr)
		{
			UI_HUD->AddToViewport();
		}
	}

	// 마우스 이벤트 관련 설정
	this->bShowMouseCursor = false;
	this->bEnableClickEvents = true;
	this->bEnableMouseOverEvents = true;
}

UUI_PlayerHUD* AMyPlayerController::GetPlayerHUD()
{
	if (UI_HUD != nullptr) return UI_HUD;

	return nullptr;
}

void AMyPlayerController::UIHPBar_UpdateHPBar(float _Ratio)
{
	if (UI_HUD != nullptr)
	{
		UI_HUD->UIHPBar_UpdateHPBar(_Ratio);
	}
}

void AMyPlayerController::UIHPBar_PlayAnim_HPBarGasping(bool _IsPlayAnim, EUMGSequencePlayMode::Type _PlayMode)
{
	if (UI_HUD != nullptr)
	{
		UI_HUD->UIHPBar_PlayAnim_HPBarGasping(_IsPlayAnim, _PlayMode);
	}
}

void AMyPlayerController::SetInputMode_GameOnly()
{
	GetWorld()->GetTimerManager().ClearTimer(TimerHandle_SetInputMode);

	FInputModeGameOnly InputMode;

	this->SetInputMode(InputMode);
}

void AMyPlayerController::SetInputMode_UIOnly()
{
	bEnableClickEvents = true;
	bEnableMouseOverEvents = true;

	FInputModeUIOnly InputMode;
	InputMode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
	InputMode.SetWidgetToFocus(GetPlayerHUD()->TakeWidget());

	this->SetInputMode(InputMode);
}

void AMyPlayerController::SetInputMode_GameAndUI()
{
	FInputModeGameAndUI InputMode;
	InputMode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);

	this->SetInputMode(InputMode);
}

void AMyPlayerController::TimerHandleFunc_SetInputModeGameOnlyAfterTime(float _Time)
{
	GetWorld()->GetTimerManager().ClearTimer(TimerHandle_SetInputMode);

	GetWorld()->GetTimerManager().SetTimer
	(
		TimerHandle_SetInputMode,
		this,
		&AMyPlayerController::SetInputMode_GameOnly,
		_Time,
		false
	);
}

void AMyPlayerController::UICrossHair_SetWeaponCrossHair_OutLine(const FString& _ImagePath)
{
	if (UI_HUD != nullptr)
	{
		UI_HUD->UICrossHair_SetWeaponCrossHair_OutLine(_ImagePath);
	}
}

void AMyPlayerController::UICrossHair_SetWeaponCrossHair_Dot(const FString& _ImagePath)
{
	if (UI_HUD != nullptr)
	{
		UI_HUD->UICrossHair_SetWeaponCrossHair_Dot(_ImagePath);
	}
}

void AMyPlayerController::UICrossHair_SetWeaponInfo(int _MaxAmmo, int _CurAmmo)
{
	if (UI_HUD != nullptr)
	{
		UI_HUD->UICrossHair_SetWeaponInfo(_MaxAmmo, _CurAmmo);
	}
}

void AMyPlayerController::UICrossHair_PlayAnimCrossHairMove(EUMGSequencePlayMode::Type _PlayMode)
{
	if (UI_HUD != nullptr)
	{
		UI_HUD->UICrossHair_PlayAnimCrossHairMove(_PlayMode);
	}
}

void AMyPlayerController::UICrossHair_SetBulletMagazineInfo(int _MaxAmmo, int _CurAmmo)
{
	if (UI_HUD != nullptr)
	{
		UI_HUD->UICrossHair_SetBulletMagazineInfo(_MaxAmmo, _CurAmmo);
	}
}

void AMyPlayerController::UICrossHair_SetBulletMagazineIndexInfo(int _Index, bool _IsUsedBullet)
{
	if (UI_HUD != nullptr)
	{
		UI_HUD->UICrossHair_SetBulletMagazineIndexInfo(_Index, _IsUsedBullet);
	}
}

void AMyPlayerController::UICrossHair_ReloadAllBullets()
{
	if (UI_HUD != nullptr)
	{
		UI_HUD->UICrossHair_ReloadAllBullets();
	}
}

void AMyPlayerController::UIImmediatelyReload_SetVisibility(ESlateVisibility _ESlateVisibility)
{
	if (UI_HUD != nullptr)
	{
		UI_HUD->UIImmediatelyReload_SetVisibility(_ESlateVisibility);
	}
}

bool AMyPlayerController::UIImmediatelyReload_CheckReloadSuccess()
{
	if (UI_HUD != nullptr)
	{
		return UI_HUD->UIImmediatelyReload_CheckReloadSuccess();
	}

	return false;
}

void AMyPlayerController::UIImmediatelyReload_RunProgressBarFillUp()
{
	if (UI_HUD != nullptr)
	{
		UI_HUD->UIImmediatelyReload_RunProgressBarFillUp();
	}
}

void AMyPlayerController::UIImmediatelyReload_PlayAnim_SmoothOpacity(bool _IsVisible, float _PlayRate)
{
	if (UI_HUD != nullptr)
	{
		UI_HUD->UIImmediatelyReload_PlayAnim_SmoothOpacity(_IsVisible, _PlayRate);
	}
}

bool AMyPlayerController::UIImmediatelyReload_GetCanControl()
{
	if (UI_HUD != nullptr)
	{
		return UI_HUD->UIImmediatelyReload_GetCanControl();
	}

	return false;
}

void AMyPlayerController::UIImmediatelyReload_SetCanControl(bool _Value)
{
	if (UI_HUD != nullptr)
	{
		UI_HUD->UIImmediatelyReload_SetCanControl(_Value);
	}
}

float AMyPlayerController::UIImmediatelyReload_GetRatioAddValue()
{
	if (UI_HUD != nullptr)
	{
		return UI_HUD->UIImmediatelyReload_GetRatioAddValue();
	}

	return -1.0f;
}

void AMyPlayerController::UIImmediatelyReload_SetRatioAddValue(float _Value)
{
	if (UI_HUD != nullptr)
	{
		UI_HUD->UIImmediatelyReload_SetRatioAddValue(_Value);
	}
}

float AMyPlayerController::UIImmediatelyReload_GetTimerRepeatTime()
{
	if (UI_HUD != nullptr)
	{
		return UI_HUD->UIImeediatelyReload_GetTimerRepeatTime();
	}

	return -1.0f;
}

void AMyPlayerController::UIImmediatelyReload_ChangeAllColor(FLinearColor _Color)
{
	if (UI_HUD != nullptr)
	{
		UI_HUD->UIImmediatelyReload_ChangeAllColor(_Color);
	}
}

FLinearColor AMyPlayerController::UIImmediatelyReload_GetSuccessColor()
{
	if (UI_HUD != nullptr)
	{
		return UI_HUD->UIImmediatelyReload_GetSuccessColor();
	}

	return FLinearColor::White;
}

FLinearColor AMyPlayerController::UIImmediatelyReload_GetFailColor()
{
	if (UI_HUD != nullptr)
	{
		return UI_HUD->UIImmediatelyReload_GetFailColor();
	}

	return FLinearColor::White;
}

FLinearColor AMyPlayerController::UIImmediatelyReload_GetIdleColor()
{
	if (UI_HUD != nullptr)
	{
		return UI_HUD->UIImmediatelyReload_GetIdleColor();
	}

	return FLinearColor::White;
}

void AMyPlayerController::UIImmediatelyReload_SetCurRatio(float _Value)
{
	if (UI_HUD != nullptr)
	{
		UI_HUD->UIImmediatelyReload_SetProgressBarRatio(_Value);
	}
}

void AMyPlayerController::UIImmediatelyReload_SetIsSuccess(bool _Value)
{
	if (UI_HUD != nullptr)
	{
		UI_HUD->UIImmediatelyReload_SetIsSuccess(_Value);
	}
}

void AMyPlayerController::UIBossHPBar_SetVisibility(ESlateVisibility _Visibility)
{
	if (UI_HUD != nullptr)
	{
		UI_HUD->UIBossHPBar_SetVisibility(_Visibility);
	}
}

void AMyPlayerController::UIBossHPBar_InitInfos()
{
	if (UI_HUD != nullptr)
	{
		UI_HUD->UIBossHPBar_InitInfos();
	}
}

void AMyPlayerController::UIBossHPBar_SetTBBossName(FName _BossName)
{
	if (UI_HUD != nullptr)
	{
		UI_HUD->UIBossHPBar_SetTBBossName(_BossName);
	}
}

void AMyPlayerController::UIBossHPBar_PlayAnim_AllPadeInOut(bool _IsPadeIn)
{
	if (UI_HUD != nullptr)
	{
		UI_HUD->UIBossHPBar_PlayAnim_AllPadeInOut(_IsPadeIn);
	}
}

void AMyPlayerController::UIBossHPBar_PlayAnim_PhaseFinish_Shaking(int _FinishPhaseNum)
{
	if (UI_HUD != nullptr)
	{
		UI_HUD->UIBossHPBar_PlayAnim_PhaseFinish_Shaking(_FinishPhaseNum);
	}
}

void AMyPlayerController::UIBossHPBar_SetHPBar_Ratio(float _Percent)
{
	if (UI_HUD != nullptr)
	{
		UI_HUD->UIBossHPBar_SetHPBar_Ratio(_Percent);
	}
}

void AMyPlayerController::UIBuffLists_SetVisibility(ESlateVisibility _Visibility)
{
	if (UI_HUD != nullptr)
	{
		UI_HUD->UIBuffLists_SetVisibility(_Visibility);
	}
}

void AMyPlayerController::UIBuffLists_AddBuffInfo(EBUFFTYPE _BuffType, float _BuffValue, bool _IsBuff, UAC_AllBuffBase* _Maker)
{
	if (UI_HUD != nullptr)
	{
		UI_HUD->UIBuffLists_AddBuffInfo(_BuffType, _BuffValue, _IsBuff, _Maker);
	}
}

void AMyPlayerController::UIPlayerScore_SetScoreText(int32 _Value)
{
	if (UI_HUD != nullptr)
	{
		UI_HUD->UIPlayerScore_SetScoreText(_Value);
	}
}

void AMyPlayerController::UIPlayerScore_PlayAnim_SmoothOpacity(bool _IsVisible)
{
	if (UI_HUD != nullptr)
	{
		UI_HUD->UIPlayerScore_PlayAnim_SmoothOpacity(_IsVisible);
	}
}

void AMyPlayerController::UIPlayerScore_PlayAnim_AddScore(bool _IsIncrease)
{
	if (UI_HUD != nullptr)
	{
		UI_HUD->UIPlayerScore_PlayAnim_AddScore(_IsIncrease);
	}
}

void AMyPlayerController::UIPlayerHUD_PlayAnimSmootOpacity(bool _IsVisible, float _PlayRate)
{
	if (UI_HUD != nullptr)
	{
		UI_HUD->UIPlayerHUD_PlayAnimSmootOpacity(_IsVisible, _PlayRate);
	}
}

void AMyPlayerController::UIGameOverAndCountDown_SetVisibility(bool _IsVisible)
{
	if (UI_HUD != nullptr)
	{
		UI_HUD->UIGameOverAndCountDown_SetVisibility(_IsVisible);
	}
}

void AMyPlayerController::UIGameOverAndCountDown_SetTimerText(int _Value)
{
	if (UI_HUD != nullptr)
	{
		UI_HUD->UIGameOverAndCountDown_SetTimerText(_Value);
	}
}

void AMyPlayerController::UIGameOverAndCountDown_PlayAnim_SmoothOpacity(bool _IsVisible, float _PlayRate)
{
	if (UI_HUD != nullptr)
	{
		UI_HUD->UIGameOverAndCountDown_PlayAnim_SmoothOpacity(_IsVisible, _PlayRate);
	}
}

void AMyPlayerController::UIGameOverAndCountDown_PlayAnim_CountDown()
{
	if (UI_HUD != nullptr)
	{
		UI_HUD->UIGameOverAndCountDown_PlayAnim_CountDown();
	}
}

void AMyPlayerController::UIThanksforwatching_TimerHandleFunc_SetSmoothVisibility()
{
	GetWorld()->GetTimerManager().SetTimer
	(
		TimerHandle_Thanksforwatching,
		this,
		&AMyPlayerController::UIThanksforwatching_PlayAnim_SmoothVisibility,
		3.0f,
		false
	);
}

void AMyPlayerController::UIThanksforwatching_PlayAnim_SmoothVisibility()
{
	GetWorld()->GetTimerManager().ClearTimer(TimerHandle_Thanksforwatching);

	if (UI_HUD != nullptr)
	{
		UI_HUD->UIThanksforwatching_PlayAnim_SmoothVisibility();
	}
}
