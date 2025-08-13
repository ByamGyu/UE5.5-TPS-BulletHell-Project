#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "UI_Thanksforwatching.generated.h"



UCLASS()
class UE5_BULLETHELL_API UUI_Thanksforwatching : public UUserWidget
{
	GENERATED_BODY()
	

public:
	virtual void NativeConstruct() override;
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;


	UFUNCTION(BlueprintCallable)
	void PlayAnim_SmoothVisibility();
	UFUNCTION(BlueprintImplementableEvent)
	void PlayAnim_SmoothVisibility_BPCall();
};
