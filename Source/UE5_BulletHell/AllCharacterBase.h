#pragma once

#include "EngineMinimal.h"
#include "GameFramework/Character.h"
#include "define.h"
#include "AllCharacterBase.generated.h"

class UMotionWarpingComponent;



UCLASS()
class UE5_BULLETHELL_API AAllCharacterBase : public ACharacter
{
	GENERATED_BODY()


public:
	AAllCharacterBase();


protected:
	virtual void BeginPlay() override;


public:	
	virtual void Tick(float DeltaTime) override;
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;


protected:
	UPROPERTY(EditAnywhere, BlueprintReadwrite, Category = CharacterInfo, meta = (AllowPrivateAccess = "true"))
	UAnimInstance* AnimInst;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = CharacterInfo, meta = (AllowPrivateAccess = "true"))
	int MaxHP;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = CharacterInfo, meta = (AllowPrivateAccess = "true"))
	int CurHP;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = CharacterInfo, meta = (AllowPrivateAccess = "true"))
	float HPRatio;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = CharacterInfo, meta = (AllowPrivateAccess = "true"))
	int DefaultDamage;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = CharacterInfo, meta = (AllowPrivateAccess = "true"))
	int Damage;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = CharacterInfo, meta = (AllowPrivateAccess = "true"))
	float DamageMultiply;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = CharacterInfo, meta = (AllowPrivateAccess = "true"))
	float DefensiveRatio;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = CharacterInfo, meta = (AllowPrivateAccess = "true"))
	float AttackSpeedRatio;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = CharacterInfo, meta = (AllowPrivateAccess = "true"))
	float DefaultMaxMovementSpeed;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = CharacterInfo, meta = (AllowPrivateAccess = "true"))
	bool IsActive;


	// 모션 워핑 관련
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = MotionWarping, meta = (AllowPrivateAccess = "true"))
	UMotionWarpingComponent* MotionWarpingComponent;

	// 노티파이 콜리전 설정 관련
	UPROPERTY()
	FTimerHandle TimerHandle_ResetCollisions;
	UPROPERTY()
	float TimerHandleVar_ResetAfterTime;
	UPROPERTY()
	bool TimerHandleVar_IsEnableCollision;
	UPROPERTY()
	bool TimerHandleVar_IsEnableGravity;

	// 무적시간 관련
	UPROPERTY()
	FTimerHandle TimerHandle_InvincibleDuringTime;
	UPROPERTY()
	float InvincibleTime = 1.5f;

	// 오버레이 머티리얼 관련
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite)
	UMaterialInterface* M_Overlay;
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite)
	UMaterialInstanceDynamic* MI_Overlay;



public:
	void SetMaxHP(const int _Value);
	int GetMaxHP() { return MaxHP; }

	// 현재 체력을 지정된 수치로 직접 바꿀때 사용
	virtual void SetCurHP(const int _Value);
	int GetCurHP() { return CurHP; }

	// 현재 체력 + 받은 대미지 계산
	virtual void CalculateCurHPWithDamage(const int _Damage, const FVector _AttackerLoc, const FVector _AttackerUpVector, const FVector _AttackerRightVector);

	// 현재 체력 비율을 지정된 수치로 직접 바꿀때 사용
	void SetHPRatio(const float _Value);
	float GetHPRatio() { return HPRatio; }
	// 현재 체력 비율을 갱신할때 사용
	void UpdateHPRatio();

	virtual void Dead(const FVector _AttackerLocation = FVector(-1.0f, -1.0f, -1.0f), bool _IsRandomPlayDeathAnim = false);

	float GetDefaultDamage() { return DefaultDamage; }
	void SetDefaultDamage(const float _Value);

	float GetDamage() { return Damage; }
	void SetDamage(const float _Value);

	float GetDamageMultiply() { return DamageMultiply; }
	void SetDamageMultiply(float _Value);

	float GetDefensiveRatio() { return DefensiveRatio; }
	void SetDefensiveRatio(const float _Value);

	bool GetIsActive() { return IsActive; }
	void SetIsActive(const bool _Value) { IsActive = _Value; }

	virtual void SetActive(const bool _Value);

	void TimerHandleFunc_RunInvincibleDuringTime(float _InvincibleTime);
	void InvincibleDuringTime();
	float GetInvincibleTime() { return InvincibleTime; }
	void SetInvincibleTime(float _Value);

	virtual void SetMotionWarpingTarget(const AActor* _Target, FVector _Offset, bool _FollowTarget);
	virtual void SetMotionWarpingLoc(const FVector _Location, FVector _Offset);

	void SetTimerHandleVarResetAfterTime(float _Value);
	float GetTimerHandleVarResetAfterTime() { return TimerHandleVar_ResetAfterTime; }
	void SetTimerHandleVarIsEnableCollision(bool _Value) { TimerHandleVar_IsEnableCollision = _Value; }
	bool GetTimerHandleVarIsEnableCollision() { return TimerHandleVar_IsEnableCollision; }
	void SetTimerHandleVarIsEnableGravity(bool _Value) { TimerHandleVar_IsEnableGravity = _Value; }
	bool GetTimerHandleVarIsEnableGravity() { return TimerHandleVar_IsEnableGravity; }

	void TimerHandleFunc_RunResetCollisionOptions();
	void ResetCollisionOptions();

	void ActiveDamagedOverlayMaterial();
	UFUNCTION(BlueprintImplementableEvent)
	void ActiveDamagedOverlayMaterial_BPCall();


	// 버프 시스템 관련
	virtual void ApplyBuffData(EBUFFTYPE _BuffType, float _BuffValue);
};
