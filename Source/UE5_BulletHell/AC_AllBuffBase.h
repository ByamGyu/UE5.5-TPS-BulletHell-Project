#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "define.h"
#include "STR_BuffInfo.h"
#include "AC_AllBuffBase.generated.h"

class AAllCharacterBase;
class UUI_BuffDetailInfo;



UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class UE5_BULLETHELL_API UAC_AllBuffBase : public UActorComponent
{
	GENERATED_BODY()


public:
	UAC_AllBuffBase();


protected:
	virtual void BeginPlay() override;


protected:
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	AAllCharacterBase* OwnerCharacter = nullptr;

		
	// 타이머 관련
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FTimerHandle TimerHandle_DestroyTimer;
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float TickPeriod = 0.1f;
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float BuffDuration = 0;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	TArray<FSTR_BuffInfo> Arr_Buffs;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	UUI_BuffDetailInfo* CreatedUI_BuffDetaiInfo;


public:
	void SetOwnerCharacter(AActor* _OwnerCharacter);

	void SetBuffDuration(int _BuffDuration);
	int GetBuffDuration() { return BuffDuration; }

	void AddBuffData(EBUFFTYPE _BuffType, float _BuffValue, bool _IsBuff);

	void TimerHandleFunc_SetDestroyTimer();
	void CheckBuffIsEnd();

	void ActiveBuffs();
	void ResetBuffs();

	UFUNCTION(BlueprintCallable)
	float GetTickPeriod() { return TickPeriod; }
	UFUNCTION(BlueprintCallable)
	void SetTickPeriod(float _Value);

	UFUNCTION(BlueprintCallable)
	UUI_BuffDetailInfo* GetUIBuffDetailInfo() { return CreatedUI_BuffDetaiInfo; }
	UFUNCTION(BlueprintCallable)
	void SetUIBuffDetailInfo(UUI_BuffDetailInfo* _UIBuffDetailInfo);
};