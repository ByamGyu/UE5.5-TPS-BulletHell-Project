#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "UI_PlayerScore.generated.h"

class APlayerCharacter;



UCLASS()
class UE5_BULLETHELL_API UUI_PlayerScore : public UUserWidget
{
	GENERATED_BODY()
	

protected:
	virtual void NativeConstruct() override; // 생성자
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;


private:
	APlayerCharacter* OwnerCharacter;


public:
	UFUNCTION(BlueprintCallable)
	APlayerCharacter* GetOwnerVar();

	UFUNCTION(BlueprintCallable)
	void InitUI(); // C++에서 호출
	UFUNCTION(BlueprintImplementableEvent)
	void InitUI_BPCall(); // BP에서 호출(C++에서는 함수 이름만 작성)

	UFUNCTION(BlueprintCallable)
	void SetScoreText(int32 _Value);
	UFUNCTION(BlueprintImplementableEvent)
	void SetScoreText_BPCall(int32 _Value);

	UFUNCTION(BlueprintCallable)
	void PlayAnim_SmoothOpacity(bool _IsVisible);
	UFUNCTION(BlueprintImplementableEvent)
	void PlayAnim_SmoothOpacity_BPCall(bool _IsVisible);

	UFUNCTION(BlueprintCallable)
	void PlayAnim_AddScore(bool _IsIncrease);
	UFUNCTION(BlueprintImplementableEvent)
	void PlayAnim_AddScore_BPCall(bool _IsIncrease);
};
