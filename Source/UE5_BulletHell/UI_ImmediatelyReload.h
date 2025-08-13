#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "UI_ImmediatelyReload.generated.h"

class UProgressBar;
class APlayerCharacter;
class UImage;



UCLASS()
class UE5_BULLETHELL_API UUI_ImmediatelyReload : public UUserWidget
{
	GENERATED_BODY()
	

protected:
	void NativeConstruct() override;
	void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;
	void NativeDestruct() override;


protected:
	APlayerCharacter* Owner;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FTimerHandle TimerHandle_ProgressbarFillUp;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float CurRatio = 0.0f; // 프로그래스바 현재 Ratio
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float SuccessMinRatio = 0.4f; // 성공 최소 수치
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float SuccessMaxRatio = 0.6f; // 성공 최대 수치

	// meta = (BindWidget) 추가하면 변수 이름과 같은 요소를 알아서 찾음
	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (BindWidget))
	UProgressBar* PB_ReloadRatio;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool IsSuccess = false;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool CanControl = true;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float TimerRepeatTime = 0.033f; // 30프레임
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float RatioAddValue = 0.0f; // 무기 수치 계산해서 실행할 때 마다 설정해야함

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FLinearColor SuccessColor; // 노란색 비슷
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FLinearColor FailColor; // 붉은색 비슷
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FLinearColor IdleColor; // 흰색 비슷

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (BindWidget))
	UImage* Image_Arrow1;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (BindWidget))
	UImage* Image_Arrow2;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (BindWidget))
	UImage* Image_Mouse;


public:
	UFUNCTION(BlueprintCallable)
	APlayerCharacter* GetOwnerVar();

	UFUNCTION(BlueprintCallable)
	float GetProgressBarRatio();
	UFUNCTION(BlueprintCallable)
	void SetProgressBarRatio(float _BarRatio);

	UFUNCTION(BlueprintCallable)
	bool GetIsSuccess() { return IsSuccess; }
	UFUNCTION(BlueprintCallable)
	void SetIsSuccess(bool _Value) { IsSuccess = _Value; }

	UFUNCTION(BlueprintCallable)
	float GetRatioAddValue() { return RatioAddValue; }
	UFUNCTION(BlueprintCallable)
	void SetRatioAddValue(float _Value) { RatioAddValue = _Value; }

	UFUNCTION(BlueprintCallable)
	float GetTimerRepeatTime() { return TimerRepeatTime; }

	UFUNCTION(BlueprintCallable)
	void RunProgressBarFillUp();
	void ProgressBarFillUp();

	UFUNCTION(BlueprintCallable)
	bool CheckReloadSuccess();

	UFUNCTION(BlueprintCallable)
	void ChangeAllColor(FLinearColor _Color);
	UFUNCTION(BlueprintImplementableEvent)
	void ChangeAllColor_BPCall(FLinearColor _Color);

	UFUNCTION(BlueprintCallable)
	bool GetCanControl() { return CanControl; }
	UFUNCTION(BlueprintCallable)
	void SetCanControl(bool _Value) { CanControl = _Value; }

	UFUNCTION(BlueprintCallable)
	void PlayAnim_SmoothOpacity(bool _IsVisible, float _PlayRate);
	UFUNCTION(BlueprintImplementableEvent)
	void PlayAnim_SmoothOpacity_BPCall(bool _IsVisible, float _PlayRate);

	UFUNCTION(BlueprintCallable)
	FLinearColor GetSuccessColor() { return SuccessColor; }
	FLinearColor GetFailColor() { return FailColor; }
	FLinearColor GetIdleColor() { return IdleColor; }
};
