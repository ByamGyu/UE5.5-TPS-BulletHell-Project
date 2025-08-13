#pragma once

#include "EngineMinimal.h"
#include "Animation/AnimInstance.h"
#include "define.h"
#include "PlayerCharacterAnimInstance.generated.h"



UCLASS()
class UE5_BULLETHELL_API UPlayerCharacterAnimInstance : public UAnimInstance
{
	GENERATED_BODY()
	

public:
	UPlayerCharacterAnimInstance();

	virtual void NativeInitializeAnimation() override;
	virtual void NativeUpdateAnimation(float DeltaSeconds) override;


private:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Info, Meta = (AllowPrivateAccess = true))
	class APlayerCharacter* Owner;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Info, Meta = (AllowPrivateAccess = true))
	float Mouse_Yaw; // Z
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Info, Meta = (AllowPrivateAccess = true))
	float Mouse_Pitch; // Y

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Info, Meta = (AllowPrivateAccess = true))
	float CurSpeed;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Info, Meta = (AllowPrivateAccess = true))
	float CurForwardMoveInputValue; // X
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Info, Meta = (AllowPrivateAccess = true))
	float CurRightMoveInputValue; // Y
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Info, Meta = (AllowPrivateAccess = true))
	float CurMoveDirection;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Info, Meta = (AllowPrivateAccess = true))
	bool IsFalling;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Info, Meta = (AllowPrivateAccess = true))
	bool IsAiming; // 캐릭터 클래스에서 갱신 해주고 있음
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Info, Meta = (AllowPrivateAccess = true))
	EPLAYER_STATE CurState;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Character, Meta = (AllowPrivateAccess = true))
	EEQUIPMENT_STATE CurEquip;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Info, Meta = (AllowPrivateAccess = true))
	FVector CurVelocity;


public:
	void SetIsAim(bool _Value) { IsAiming = _Value; }
	float GetMouseYaw() { return Mouse_Yaw; }
	float GetMousePitch() { return Mouse_Pitch; }


	// IK_Hand에 사용할 소켓 위치 정보
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Character, Meta = (AllowPrivateAccess = true))
	FTransform IK_HandL_SocketTransform;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Character, Meta = (AllowPrivateAccess = true))
	FTransform IK_HandR_SocketTransform;


public:
	// 이 함수 몽타주 경로 받아와서 실행시키면 좋을 듯? 이름도 바꾸고.
	//void PlayMontage_AMDashF0();


	// 내적 외적 계산
private:
	float DotProductResult();
	float DotProductResultDegree();
	float CrossProductResult();
	float CalculMoveDirection();


	// 노티파이 관련
private:
	UFUNCTION()
	void AnimNotify_InitState();
};
