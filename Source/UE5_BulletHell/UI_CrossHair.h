#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "UI_CrossHair.generated.h"

class APlayerCharacter;
class UUI_ImmediatelyReload;



UCLASS()
class UE5_BULLETHELL_API UUI_CrossHair : public UUserWidget
{
	GENERATED_BODY()
	

public:
	virtual void NativeConstruct() override;
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;


protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite)
	APlayerCharacter* Owner;
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite)
	UUI_ImmediatelyReload* UI_ImmediatelyReload;
		

public:
	UFUNCTION(BlueprintCallable)
	APlayerCharacter* GetOwnerVar();


	UFUNCTION(BlueprintCallable)
	void InitUI(); // C++에서 호출
	UFUNCTION(BlueprintImplementableEvent)
	void InitUI_BPCall(); // BP에서 호출(C++에서는 함수 이름만 작성)

	UFUNCTION(BlueprintCallable)
	void ChangeCrossHairImage_OutLine(const FString& _ImagePath);
	UFUNCTION(BlueprintImplementableEvent)
	void ChangeCrossHairImage_OutLine_BPCall(UTexture2D* _Image);

	UFUNCTION(BlueprintCallable)
	void ChangeCrossHairImage_Dot(const FString& _ImagePath);
	UFUNCTION(BlueprintImplementableEvent)
	void ChangeCrossHairImage_Dot_BPCall(UTexture2D* _Image);

	UFUNCTION(BlueprintCallable)
	void ChangeAmmoInfo(int _MaxAmmo, int _CurAmmo);
	UFUNCTION(BlueprintImplementableEvent)
	void ChangeAmmoInfo_BPCall(int _MaxAmmo, int _CurAmmo);

	UFUNCTION(BlueprintCallable)
	void PlayAnim_SmoothOpacityCrossHair(bool _Isvisible);
	UFUNCTION(BlueprintImplementableEvent)
	void PlayAnim_SmoothOpacityCrossHair_BPCall(bool _Isvisible);

	UFUNCTION(BlueprintCallable)
	void PlayAnim_MoveCrossHair(EUMGSequencePlayMode::Type _PlayMode);
	UFUNCTION(BlueprintImplementableEvent)
	void PlayAnim_MoveCrossHair_BPCall(EUMGSequencePlayMode::Type _PlayMode);

	UFUNCTION(BlueprintCallable)
	void SetBulletMagazineInfo(int _MaxAmmo, int _CurAmmo);
	UFUNCTION(BlueprintImplementableEvent)
	void SetBulletMagazineInfo_BPCall(int _MaxAmmo, int _CurAmmo);

	UFUNCTION(BlueprintCallable)
	void SetBulletMagazineIndexInfo(int _Index, bool _IsUsedBullet);
	UFUNCTION(BlueprintImplementableEvent)
	void SetBulletMagazineIndexInfo_BPCall(int _Index, bool _IsUsedBullet);

	UFUNCTION(BlueprintCallable)
	void ReloadAllBullets();
	UFUNCTION(BlueprintImplementableEvent)
	void ReloadAllBullets_BPCall();

	UFUNCTION(BlueprintCallable)
	UUI_ImmediatelyReload* GetUI_ImmediatelyReload();
};
