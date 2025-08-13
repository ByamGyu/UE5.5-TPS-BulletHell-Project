#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "UI_BuffDetailInfo.generated.h"

class APlayerCharacter;
class UAC_AllBuffBase;



UCLASS()
class UE5_BULLETHELL_API UUI_BuffDetailInfo : public UUserWidget
{
	GENERATED_BODY()
	

public:
	virtual void NativeConstruct() override; // 생성자
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;


protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite)
	UAC_AllBuffBase* OwnerAC;
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite)
	APlayerCharacter* OwnerCharacter;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FLinearColor ImageColor_Buff;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FLinearColor ImageColor_Debuff;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FLinearColor TextColor_Buff;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FLinearColor TextColor_Debuff;


public:
	UFUNCTION(BlueprintCallable)
	UAC_AllBuffBase* GetOwnerAC() { return OwnerAC; }
	UFUNCTION(BlueprintCallable)
	void SetOwnerAC(UAC_AllBuffBase* _OwnerAC);

	UFUNCTION(BlueprintCallable)
	APlayerCharacter* GetOwnerCharacterVar();

	UFUNCTION(BlueprintCallable)
	void InitUI();
	UFUNCTION(BlueprintImplementableEvent)
	void InitUI_BPCall();

	UFUNCTION(BlueprintCallable)
	void ChangeBuffImage(const FString& _ImagePath);
	UFUNCTION(BlueprintImplementableEvent)
	void ChangeBuffImage_BPCall(UTexture2D* _Image);

	UFUNCTION(BlueprintCallable)
	void SetTextBlock(const FText& _BuffDescription);
	UFUNCTION(BlueprintImplementableEvent)
	void SetTextBlock_BPCall(const FText& _BuffDescription);

	UFUNCTION(BlueprintCallable)
	void SetImageColor(bool _IsBuff);
	UFUNCTION(BlueprintImplementableEvent)
	void SetImageColor_BPCall(bool _IsBuff);

	UFUNCTION(BlueprintCallable)
	void SetTextColor(bool _IsBuff);
	UFUNCTION(BlueprintImplementableEvent)
	void SetTextColor_BPCall(bool _IsBuff);

	UFUNCTION(BlueprintCallable)
	void PlayAnim_SmoothOpacity(bool _IsVisible);
	UFUNCTION(BlueprintImplementableEvent)
	void PlayAnim_SmoothOpacity_BPCall(bool _IsVisible);

	UFUNCTION(BlueprintCallable)
	void PlayAnim_Appear(bool _IsBuff);
	UFUNCTION(BlueprintImplementableEvent)
	void PlayAnim_Appear_BPCall(bool _IsBuff);
};
