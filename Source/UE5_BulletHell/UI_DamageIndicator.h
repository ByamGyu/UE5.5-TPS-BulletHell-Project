#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "UI_DamageIndicator.generated.h"



UCLASS()
class UE5_BULLETHELL_API UUI_DamageIndicator : public UUserWidget
{
	GENERATED_BODY()
	

public:
	virtual void NativeConstruct() override;
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;


public:
	UFUNCTION(BlueprintCallable, Category = "UI_DamageIndicator")
	void SetDamage(int _Value);
	UFUNCTION(BlueprintImplementableEvent)
	void SetDamage_BPCall(int _Value);


	UFUNCTION(BlueprintCallable, Category = "UI_DamageIndicator")
	void PlayAnim_MoveText(EUMGSequencePlayMode::Type _PlayMode);
	UFUNCTION(BlueprintImplementableEvent)
	void PlayAnim_MoveText_BPCall(EUMGSequencePlayMode::Type _PlayMode);
};