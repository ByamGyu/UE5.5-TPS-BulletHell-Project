#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "UI_MonsterHPBar.generated.h"



UCLASS()
class UE5_BULLETHELL_API UUI_MonsterHPBar : public UUserWidget
{
	GENERATED_BODY()
	

public:
	virtual void NativeConstruct() override;
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;


protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	AActor* OwnerActor;


public:
	UFUNCTION(BlueprintCallable, Category = "UI_MonsterHPBar")
	void UpdateHPBar(float _CurRatio);
	UFUNCTION(BlueprintImplementableEvent)
	void UpdateHPBar_BPCall(float _CurRatio);

	UFUNCTION(BlueprintCallable, Category = "UI_MonsterHPBar")
	void PlayAnim_SmoothDecreaseHPBar(EUMGSequencePlayMode::Type _PlayMode);
	UFUNCTION(BlueprintImplementableEvent)
	void PlayAnim_SmoothDecreaseHPBar_BPCall(EUMGSequencePlayMode::Type _PlayMode);

	UFUNCTION(BlueprintCallable, Category = "UI_MonsterHPBar")
	void SetOwnerActor(AActor* _OwnerActor);

	UFUNCTION(BlueprintCallable, Category = "UI_MonsterHPBar")
	void InitHPBar(); // BP에서 HP관련된 요소도 전부 Init함
	UFUNCTION(BlueprintImplementableEvent)
	void InitHPBar_BPCall();
};
