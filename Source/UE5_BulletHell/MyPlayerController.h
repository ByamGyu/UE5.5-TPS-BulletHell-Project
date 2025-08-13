#pragma once

#include "EngineMinimal.h"
#include "GameFramework/PlayerController.h"
#include "Animation/UMGSequencePlayer.h"
#include "STR_BuffInfo.h"
#include "MyPlayerController.generated.h"

class UUI_PlayerHUD;
class UAC_AllBuffBase;



UCLASS()
class UE5_BULLETHELL_API AMyPlayerController : public APlayerController
{
	GENERATED_BODY()
	

public:
	AMyPlayerController();


protected:
	void BeginPlay() override;


protected:
	// 주의! 저장은 UserWidget 형식으로 하고, 사용할 때 캐스팅 해야함
	UPROPERTY()
	TSubclassOf<UUserWidget> BPUI_HUD_Class;
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite)
	UUI_PlayerHUD* UI_HUD;

	UPROPERTY()
	FTimerHandle TimerHandle_SetInputMode;

	UPROPERTY()
	FTimerHandle TimerHandle_Thanksforwatching;


public:
	UFUNCTION(BlueprintCallable)
	UUI_PlayerHUD* GetPlayerHUD();


	// HPBar 관련
	UFUNCTION(BlueprintCallable)
	void UIHPBar_UpdateHPBar(float _Ratio);
	UFUNCTION(BlueprintCallable)
	void UIHPBar_PlayAnim_HPBarGasping(bool _IsPlayAnim, EUMGSequencePlayMode::Type _PlayMode);


	// 플레이어 입력 관련
	UFUNCTION(BlueprintCallable)
	void SetInputMode_GameOnly();
	UFUNCTION(BlueprintCallable)
	void SetInputMode_UIOnly();
	UFUNCTION(BlueprintCallable)
	void SetInputMode_GameAndUI();

	void TimerHandleFunc_SetInputModeGameOnlyAfterTime(float _Time);


	// 크로스헤어 관련
	UFUNCTION(BlueprintCallable)
	void UICrossHair_SetWeaponCrossHair_OutLine(const FString& _ImagePath);
	UFUNCTION(BlueprintCallable)
	void UICrossHair_SetWeaponCrossHair_Dot(const FString& _ImagePath);
	UFUNCTION(BlueprintCallable)
	void UICrossHair_SetWeaponInfo(int _MaxAmmo, int _CurAmmo);
	UFUNCTION(BlueprintCallable)
	void UICrossHair_PlayAnimCrossHairMove(EUMGSequencePlayMode::Type _PlayMode);

	UFUNCTION(BlueprintCallable)
	void UICrossHair_SetBulletMagazineInfo(int _MaxAmmo, int _CurAmmo);
	UFUNCTION(BlueprintCallable)
	void UICrossHair_SetBulletMagazineIndexInfo(int _Index, bool _IsUsedBullet);
	UFUNCTION(BlueprintCallable)
	void UICrossHair_ReloadAllBullets();


	// 크로스헤어에 있는 빠른 재장전 UI 관련
	UFUNCTION(BlueprintCallable)
	void UIImmediatelyReload_SetVisibility(ESlateVisibility _ESlateVisibility);
	UFUNCTION(BlueprintCallable)
	bool UIImmediatelyReload_CheckReloadSuccess();
	UFUNCTION(BlueprintCallable)
	void UIImmediatelyReload_RunProgressBarFillUp();
	UFUNCTION(BlueprintCallable)
	void UIImmediatelyReload_PlayAnim_SmoothOpacity(bool _IsVisible, float _PlayRate);
	UFUNCTION(BlueprintCallable)
	bool UIImmediatelyReload_GetCanControl();
	UFUNCTION(BlueprintCallable)
	void UIImmediatelyReload_SetCanControl(bool _Value);
	UFUNCTION(BlueprintCallable)
	float UIImmediatelyReload_GetRatioAddValue();
	UFUNCTION(BlueprintCallable)
	void UIImmediatelyReload_SetRatioAddValue(float _Value);
	UFUNCTION(BlueprintCallable)
	float UIImmediatelyReload_GetTimerRepeatTime();
	UFUNCTION(BlueprintCallable)
	void UIImmediatelyReload_ChangeAllColor(FLinearColor _Color);
	UFUNCTION(BlueprintCallable)
	FLinearColor UIImmediatelyReload_GetSuccessColor();
	UFUNCTION(BlueprintCallable)
	FLinearColor UIImmediatelyReload_GetFailColor();
	UFUNCTION(BlueprintCallable)
	FLinearColor UIImmediatelyReload_GetIdleColor();
	UFUNCTION(BlueprintCallable)
	void UIImmediatelyReload_SetCurRatio(float _Value);
	UFUNCTION(BlueprintCallable)
	void UIImmediatelyReload_SetIsSuccess(bool _Value);


	// 보스 체력바 관련
	UFUNCTION(BlueprintCallable)
	void UIBossHPBar_SetVisibility(ESlateVisibility _Visibility);
	UFUNCTION(BlueprintCallable)
	void UIBossHPBar_InitInfos();
	UFUNCTION(BlueprintCallable)
	void UIBossHPBar_SetTBBossName(FName _BossName);
	UFUNCTION(BlueprintCallable)
	void UIBossHPBar_PlayAnim_AllPadeInOut(bool _IsPadeIn);
	UFUNCTION(BlueprintCallable)
	void UIBossHPBar_PlayAnim_PhaseFinish_Shaking(int _FinishPhaseNum);
	UFUNCTION(BlueprintCallable)
	void UIBossHPBar_SetHPBar_Ratio(float _Percent);


	// 버프 목록 관련
	UFUNCTION(BlueprintCallable)
	void UIBuffLists_SetVisibility(ESlateVisibility _Visibility);
	UFUNCTION(BlueprintCallable)
	void UIBuffLists_AddBuffInfo(EBUFFTYPE _BuffType, float _BuffValue, bool _IsBuff, UAC_AllBuffBase* _Maker);


	// 플레이어 점수 관련
	UFUNCTION(BlueprintCallable)
	void UIPlayerScore_SetScoreText(int32 _Value);
	UFUNCTION(BlueprintCallable)
	void UIPlayerScore_PlayAnim_SmoothOpacity(bool _IsVisible);
	UFUNCTION(BlueprintCallable)
	void UIPlayerScore_PlayAnim_AddScore(bool _IsIncrease);


	// 플레이어 HUD 관련
	UFUNCTION(BlueprintCallable)
	void UIPlayerHUD_PlayAnimSmootOpacity(bool _IsVisible, float _PlayRate);


	// 플레이어 게임 오버 관련
	UFUNCTION(BlueprintCallable)
	void UIGameOverAndCountDown_SetVisibility(bool _IsVisible);
	UFUNCTION(BlueprintCallable)
	void UIGameOverAndCountDown_SetTimerText(int _Value);
	UFUNCTION(BlueprintCallable)
	void UIGameOverAndCountDown_PlayAnim_SmoothOpacity(bool _IsVisible, float _PlayRate);
	UFUNCTION(BlueprintCallable)
	void UIGameOverAndCountDown_PlayAnim_CountDown();


	// 게임 끝 UI 관련
	UFUNCTION(BlueprintCallable)
	void UIThanksforwatching_TimerHandleFunc_SetSmoothVisibility();
	UFUNCTION(BlueprintCallable)
	void UIThanksforwatching_PlayAnim_SmoothVisibility();
};
