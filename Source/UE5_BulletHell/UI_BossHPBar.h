#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "UI_BossHPBar.generated.h"

class AEnemy_Boss_Final;



UCLASS()
class UE5_BULLETHELL_API UUI_BossHPBar : public UUserWidget
{
	GENERATED_BODY()
	

public:
	virtual void NativeConstruct() override;
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;


public:
	UFUNCTION(BlueprintCallable)
	void InitInfos(); // C++에서 호출
	UFUNCTION(BlueprintImplementableEvent)
	void InitInfos_BPCall(); // BP에서 호출(C++에서는 함수 이름만 작성)

	UFUNCTION(BlueprintCallable)
	void SetTBBossName(FName _BossName);
	UFUNCTION(BlueprintImplementableEvent)
	void SetTBBossName_BPCall(FName _BossName);

	UFUNCTION(BlueprintCallable)
	void PlayAnim_AllPadeInOut(bool _IsPadeIn);
	UFUNCTION(BlueprintImplementableEvent)
	void PlayAnim_AllPadeInOut_BPCall(bool _IsPadeIn);

	UFUNCTION(BlueprintCallable)
	void PlayAnim_PhaseFinish_Shaking(int _FinishedPhaseNum);
	UFUNCTION(BlueprintImplementableEvent)
	void PlayAnim_PhaseFinish_Shaking_BPCall(int _FinishedPhaseNum);

	UFUNCTION(BlueprintCallable)
	void SetHPBar_Ratio(float _Percent);
	UFUNCTION(BlueprintImplementableEvent)
	void SetHPBar_Ratio_BPCall(float _Percent);
};
