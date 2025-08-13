#pragma once

#include "EngineMinimal.h"
#include "GameFramework/Actor.h"
#include "Animation/UMGSequencePlayer.h"
#include "DamageIndicator.generated.h"

class UWidgetComponent;
class UUI_DamageIndicator;


UCLASS()
class UE5_BULLETHELL_API ADamageIndicator : public AActor
{
	GENERATED_BODY()
	

public:
	ADamageIndicator();


protected:
	virtual void BeginPlay() override;


public:
	virtual void Tick(float DeltaTime) override;


protected:
	UPROPERTY(BlueprintReadWrite)
	bool IsActive = false;

	UPROPERTY(BlueprintReadWrite)
	UWidgetComponent* WidgetComponent;

	UPROPERTY(BlueprintReadWrite)
	UUI_DamageIndicator* UI_DamageIndicator;

	UPROPERTY()
	FTimerHandle TimerHandle_DeActive;


public:
	UFUNCTION(BlueprintCallable)
	void SetDamageText(int _Value);
	UFUNCTION(BlueprintCallable)
	void PlayUIAnim_MoveText(EUMGSequencePlayMode::Type _PlayMode);

	UFUNCTION(BlueprintCallable)
	void SetActive(bool _Value);
	UFUNCTION(BlueprintCallable)
	bool GetIsActive() { return IsActive; }

	void TimerHandleFunction_RunDeActive();
	void RunDeActiveByTimer();
};
