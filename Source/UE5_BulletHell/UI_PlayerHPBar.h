#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "UI_PlayerHPBar.generated.h"

//class UProgressBar;
class APlayerCharacter;



UCLASS()
class UE5_BULLETHELL_API UUI_PlayerHPBar : public UUserWidget
{
	GENERATED_BODY()


public:
	virtual void NativeConstruct() override;
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;


private:
	APlayerCharacter* Owner;


public:
	UFUNCTION(BlueprintCallable)
	APlayerCharacter* GetOwnerVar();

	UFUNCTION(BlueprintCallable)
	void InitUI(); // C++에서 호출
	UFUNCTION(BlueprintImplementableEvent)
	void InitUI_BPCall(); // BP에서 호출(C++에서는 함수 이름만 작성)


	UFUNCTION(BlueprintCallable)
	void SetHPBarRatio(float _HPBarRatio);
	UFUNCTION(BlueprintImplementableEvent)
	void SetHPBarRatio_BPCall(float _HPBarRatio); // BP에서 호출(C++에서는 함수 이름만 작성)


	UFUNCTION(BlueprintCallable)
	void PlayAnim_HPBarGasping(bool _IsPlayAnim, EUMGSequencePlayMode::Type _PlayMode);
	UFUNCTION(BlueprintImplementableEvent)
	void PlayAnim_HPBarGasping_BPCall(bool _IsPlayAnim, EUMGSequencePlayMode::Type _PlayMode); // BP에서 호출(C++에서는 함수 이름만 작성)


	UFUNCTION(BlueprintCallable)
	void PlayAnim_HPBarSmoothOpacity(bool _IsVisible);
	UFUNCTION(BlueprintImplementableEvent)
	void PlayAnim_HPBarSmoothOpacity_BPCall(bool _IsVisible); // BP에서 호출(C++에서는 함수 이름만 작성)
};
