#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "STR_BuffInfo.h"
#include "UI_BuffLists.generated.h"

class APlayerCharacter;
class UAC_AllBuffBase;



UCLASS()
class UE5_BULLETHELL_API UUI_BuffLists : public UUserWidget
{
	GENERATED_BODY()
	

public:
	virtual void NativeConstruct() override; // 생성자
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;


protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite)
	APlayerCharacter* OwnerCharacter;


public:
	UFUNCTION(BlueprintCallable)
	APlayerCharacter* GetOwnerCharacterVar();

	UFUNCTION(BlueprintCallable)
	void InitUI();
	UFUNCTION(BlueprintImplementableEvent)
	void InitUI_BPCall();

	UFUNCTION(BlueprintCallable)
	void AddBuffInfo(EBUFFTYPE _BuffType, float _BuffValue, bool _IsBuff, UAC_AllBuffBase* _Maker);
	UFUNCTION(BlueprintImplementableEvent)
	void AddBuffInfo_BPCall(EBUFFTYPE _BuffType, float _BuffValue, bool _IsBuff, UAC_AllBuffBase* _Maker);

	UFUNCTION(BlueprintCallable)
	void DeleteBuffInfo();
	UFUNCTION(BlueprintImplementableEvent)
	void DeleteBuffInfo_BPCall();
};
