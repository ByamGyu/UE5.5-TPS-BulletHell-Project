#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "STR_BuffInfo.h"
#include "UI_PlayerHUD.generated.h"

class UUI_PlayerHPBar;
class UUI_CrossHair;
class UUI_BossHPBar;
class UUI_BuffLists;
class UAC_AllBuffBase;
class UUI_PlayerScore;
class UUI_GameOverAndCountDown;
class UUI_Thanksforwatching;



UCLASS()
class UE5_BULLETHELL_API UUI_PlayerHUD : public UUserWidget
{
	GENERATED_BODY()
	

protected:
	virtual void NativeConstruct() override; // 생성자
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;



protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite)
	UUI_PlayerHPBar* UI_PlayerHPBar;
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite)
	UUI_CrossHair* UI_PlayerCrossHair;
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite)
	UUI_BossHPBar* UI_BossHPBar;
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite)
	UUI_BuffLists* UI_BuffLists;
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite)
	UUI_PlayerScore* UI_PlayerScore;
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite)
	UUI_GameOverAndCountDown* UI_GameOverAndCountDown;
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite)
	UUI_Thanksforwatching* UI_Thanksforwatching;


public:
	// 필요하면 각 UI 요소 보내주기 (되도록 그러지 말 것)
	// 호출 구조: 플레이어 컨트롤러에서 UI_PlayerHUD의 함수 호출하고 여기 함수에서 처리
	UFUNCTION(BlueprintCallable)
	UUI_PlayerHPBar* GetUI_PlayerHPBar();
	UFUNCTION(BlueprintCallable)
	UUI_CrossHair* GetUI_PlayerCrossHair();
	UFUNCTION(BlueprintCallable)
	UUI_BossHPBar* GetUI_BossHPBar();
	UFUNCTION(BlueprintCallable)
	UUI_BuffLists* GetUI_BuffLists();
	UFUNCTION(BlueprintCallable)
	UUI_PlayerScore* GetUI_PlayerScore();
	UFUNCTION(BlueprintCallable)
	UUI_GameOverAndCountDown* GetUI_GameOverAndCountDown();


	// 모든 HUD 요소들 보이기 관련
	UFUNCTION(BlueprintCallable)
	void UIPlayerHUD_PlayAnimSmootOpacity(bool _IsVisible, float _PlayRate);
	UFUNCTION(BlueprintImplementableEvent)
	void UIPlayerHUD_PlayAnimSmootOpacity_BPCall(bool _IsVisible, float _PlayRate);


	// HPBar 관련
	UFUNCTION(BlueprintCallable)
	void UIHPBar_UpdateHPBar(float _Ratio);
	UFUNCTION(BlueprintCallable)
	void UIHPBar_PlayAnim_HPBarGasping(bool _IsPlayAnim, EUMGSequencePlayMode::Type _PlayMode);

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

	// 크로스헤어에 있는 즉시 재장전 UI 관련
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
	float UIImeediatelyReload_GetTimerRepeatTime();
	UFUNCTION(BlueprintCallable)
	void UIImmediatelyReload_ChangeAllColor(FLinearColor _Color);
	UFUNCTION(BlueprintCallable)
	void UIImmediatelyReload_SetIsSuccess(bool _Value);
	UFUNCTION(BlueprintCallable)
	void UIImmediatelyReload_SetProgressBarRatio(float _Value);
	UFUNCTION(BlueprintCallable)
	FLinearColor UIImmediatelyReload_GetSuccessColor();
	UFUNCTION(BlueprintCallable)
	FLinearColor UIImmediatelyReload_GetFailColor();
	UFUNCTION(BlueprintCallable)
	FLinearColor UIImmediatelyReload_GetIdleColor();

	// 보스 체력바 관련
	UFUNCTION(BlueprintCallable)
	void UIBossHPBar_SetVisibility(ESlateVisibility _Visibility);
	UFUNCTION(BlueprintCallable)
	void UIBossHPBar_SetTBBossName(FName _BossName);
	UFUNCTION(BlueprintCallable)
	void UIBossHPBar_InitInfos();
	UFUNCTION(BlueprintCallable)
	void UIBossHPBar_PlayAnim_AllPadeInOut(bool _IsPadeIn);
	UFUNCTION(BlueprintCallable)
	void UIBossHPBar_PlayAnim_PhaseFinish_Shaking(int _FinishPhaseNum);
	UFUNCTION(BlueprintCallable)
	void UIBossHPBar_SetHPBar_Ratio(float _Percent);

	// 버프 리스트 관련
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

	// 플레이어 게임 오버 관련
	void UIGameOverAndCountDown_SetVisibility(bool _IsVisible);
	UFUNCTION(BlueprintCallable)
	void UIGameOverAndCountDown_SetTimerText(int _Value);
	UFUNCTION(BlueprintCallable)
	void UIGameOverAndCountDown_PlayAnim_SmoothOpacity(bool _IsVisible, float _PlayRate);
	UFUNCTION(BlueprintCallable)
	void UIGameOverAndCountDown_PlayAnim_CountDown();

	// 게임 끝 UI 관련
	UFUNCTION(BlueprintCallable)
	void UIThanksforwatching_PlayAnim_SmoothVisibility();
};
