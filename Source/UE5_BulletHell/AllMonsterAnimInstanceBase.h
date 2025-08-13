#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimInstance.h"

#include "define.h"
#include <Engine/Engine.h>
#include "AllMonsterBase.h"

#include "AllMonsterAnimInstanceBase.generated.h"



UCLASS()
class UE5_BULLETHELL_API UAllMonsterAnimInstanceBase : public UAnimInstance
{
	GENERATED_BODY()
	


public:
	UAllMonsterAnimInstanceBase();

	virtual void NativeInitializeAnimation() override;
	virtual void NativeUpdateAnimation(float DeltaSeconds) override;


protected:
	UPROPERTY(VisibleDefaultsOnly, BlueprintReadOnly, Category = Info, Meta = (AllowPrivateAccess = true))
	AAllMonsterBase* Owner;
	UPROPERTY(VisibleDefaultsOnly, BlueprintReadOnly, Category = Info, Meta = (AllowPrivateAccess = true))
	AActor* Target;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Info, Meta = (AllowPrivateAccess = true))
	EENEMY_STATE CurState;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Info, Meta = (AllowPrivateAccess = true))
	float CurSpeed;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Info, Meta = (AllowPrivateAccess = true))
	float CurMoveDirection; // 바라보는 방향을 기준으로 움직이는 방향을 의미함


	// 노티파이들
protected:
	UFUNCTION()
	void AnimNotify_InitState();
	UFUNCTION()
	void AnimNotify_TurnOnAuraEffect();
	UFUNCTION()
	void AnimNotify_TurnOffAuraEffect();


	// 내적 외적 계산
protected:
	float DotProductResult();
	float DotProductResultDegree();
	float CrossProductResult();
	float CalculMoveDirection();
};
