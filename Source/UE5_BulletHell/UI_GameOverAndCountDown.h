#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "UI_GameOverAndCountDown.generated.h"

class APlayerCharacter;



UCLASS()
class UE5_BULLETHELL_API UUI_GameOverAndCountDown : public UUserWidget
{
	GENERATED_BODY()
	

protected:
	virtual void NativeConstruct() override; // 생성자
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;


protected:
	APlayerCharacter* OwnerCharacter;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int CountDownVar = 10;


public:
	UFUNCTION(BlueprintCallable)
	APlayerCharacter* GetOwnerVar();

	UFUNCTION(BlueprintCallable)
	void SetCountDownText(int _Value);
	UFUNCTION(BlueprintImplementableEvent)
	void SetCountDownText_BPCall(int _Value);

	// 이거 제거
	UFUNCTION(BlueprintCallable)
	void StartCountDown();
	UFUNCTION(BlueprintImplementableEvent)
	void StartCountDown_BPCall();

	UFUNCTION(BlueprintCallable)
	void PlayAnim_SmoothOpacity(bool _IsVisible, float _PlayRate);
	UFUNCTION(BlueprintImplementableEvent)
	void PlayAnim_SmoothOpacity_BPCall(bool _IsVisible, float _PlayRate);

	UFUNCTION(BlueprintCallable)
	void PlayAnim_CountDown();
	UFUNCTION(BlueprintImplementableEvent)
	void PlayAnim_CountDown_BPCall();

	UFUNCTION(BlueprintCallable)
	void PlayAnim_LowHealthOpacity();
	UFUNCTION(BlueprintImplementableEvent)
	void PlayAnim_LowHealthOpacity_BPCall();

	UFUNCTION(BlueprintCallable)
	void PlayAnim_HeartBeat();
	UFUNCTION(BlueprintImplementableEvent)
	void PlayAnim_HeartBeat_BPCall();
};