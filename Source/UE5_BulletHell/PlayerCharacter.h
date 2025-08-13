#pragma once

#include "EngineMinimal.h"
#include "AllCharacterBase.h"
#include "define.h"
#include "PlayerCharacter.generated.h"

class USpringArmComponent;
class UCameraComponent;
class UInputMappingContext;
class UInputAction;
struct FInputActionValue;

class UNiagaraComponent;
class UNiagaraSystem;

class AMyPlayerController;
class AMyPlayerState;

class AAllWeaponBase;
class AWeapon_Rifle;
class AWeapon_Shotgun;
class AWeapon_PlayerCharacterSword;
class AGrapplingHook;

class AAllItemBase;
class UAC_AllBuffBase;



UCLASS()
class UE5_BULLETHELL_API APlayerCharacter : public AAllCharacterBase
{
	GENERATED_BODY()
	

public:
	APlayerCharacter();


private:
	UPROPERTY()
	AMyPlayerController* MyPlayerController;

	UPROPERTY()
	AMyPlayerState* MyPlayerState;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = Camera, meta = (AllowPrivateAccess = "true"))
	USpringArmComponent* CameraBoom;
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = Camera, meta = (AllowPrivateAccess = "true"))
	UCameraComponent* FollowCamera;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Input, meta = (AllowPrivateAccess = "true"))
	UInputMappingContext* DefaultMappingContext;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Input, meta = (AllowPrivateAccess = "true"))
	UInputAction* JumpAction;
	UPROPERTY(EditAnywhere, BlueprintReadwrite, Category = Input, meta = (AllowPrivateAccess = "true"))
	UInputAction* MoveAction;
	UPROPERTY(EditAnywhere, BlueprintReadwrite, Category = Input, meta = (AllowPrivateAccess = "true"))
	UInputAction* LookAction;
	UPROPERTY(EditAnywhere, BlueprintReadwrite, Category = Input, meta = (AllowPrivateAccess = "true"))
	UInputAction* DashAction;
	UPROPERTY(EditAnywhere, BlueprintReadwrite, Category = Input, meta = (AllowPrivateAccess = "true"))
	UInputAction* FireAction;
	UPROPERTY(EditAnywhere, BlueprintReadwrite, Category = Input, meta = (AllowPrivateAccess = "true"))
	UInputAction* AttackMeleeAction;
	UPROPERTY(EditAnywhere, BlueprintReadwrite, Category = Input, meta = (AllowPrivateAccess = "true"))
	UInputAction* AimAction;
	UPROPERTY(EditAnywhere, BlueprintReadwrite, Category = Input, meta = (AllowPrivateAccess = "true"))
	UInputAction* ReloadAction;
	UPROPERTY(EditAnywhere, BlueprintReadwrite, Category = Input, meta = (AllowPrivateAccess = "true"))
	UInputAction* GrapplingHookAction;
	UPROPERTY(EditAnywhere, BlueprintReadwrite, Category = Input, meta = (AllowPrivateAccess = "true"))
	UInputAction* InteractAction;
	UPROPERTY(EditAnywhere, BlueprintReadwrite, Category = Input, meta = (AllowPrivateAccess = "true"))
	UInputAction* TestInput;


	// 상태 관련 변수들(여기와 애님인스턴스가 사용)
	UPROPERTY(EditAnywhere, BlueprintReadwrite, Category = Info, meta = (AllowPrivateAccess = "true"))
	EPLAYER_STATE CurState;
	UPROPERTY(EditAnywhere, BlueprintReadwrite, Category = Info, meta = (AllowPrivateAccess = "true"))
	EEQUIPMENT_STATE Cur_Equip;
	UPROPERTY(EditAnywhere, BlueprintReadwrite, Category = Info, meta = (AllowPrivateAccess = "true"))
	bool IsAiming;


	// 장비(무기)
	UPROPERTY(EditAnywhere, BlueprintReadwrite, Category = Info, meta = (AllowPrivateAccess = "true"))
	AAllWeaponBase* Weapon;
	UPROPERTY(EditAnywhere, BlueprintReadwrite, Category = Info, meta = (AllowPrivateAccess = "true"))
	AWeapon_PlayerCharacterSword* Weapon_Melee;
	UPROPERTY(EditAnywhere, BlueprintReadwrite, Category = Info, meta = (AllowPrivateAccess = "true"))
	TSubclassOf<AWeapon_Rifle> WeaponClass_Rifle;
	UPROPERTY(EditAnywhere, BlueprintReadwrite, Category = Info, meta = (AllowPrivateAccess = "true"))
	TSubclassOf<AWeapon_Shotgun> WeaponClass_Shotgun;
	UPROPERTY(EditAnywhere, BlueprintReadwrite, Category = Info, meta = (AllowPrivateAccess = "true"))
	TSubclassOf<AWeapon_PlayerCharacterSword> WeaponClass_Sword;


	// 소켓 이름 정보
	UPROPERTY(EditAnywhere, BlueprintReadwrite, Category = Info, meta = (AllowPrivateAccess = "true"))
	FName WeaponSocketName_Pistol;
	UPROPERTY(EditAnywhere, BlueprintReadwrite, Category = Info, meta = (AllowPrivateAccess = "true"))
	FName WeaponSocketName_Rifle;
	UPROPERTY(EditAnywhere, BlueprintReadwrite, Category = Info, meta = (AllowPrivateAccess = "true"))
	FName WeaponSocketName_Shotgun;
	UPROPERTY(EditAnywhere, BlueprintReadwrite, Category = Info, meta = (AllowPrivateAccess = "true"))
	FName WeaponSocketName_Sword;

	// 부활 관련
	UPROPERTY(EditAnywhere, BlueprintReadwrite, Category = Info, meta = (AllowPrivateAccess = "true"))
	int ReviveCost = 1000;


	// 이동 관련 변수값들(애님인스턴스가 사용함)
private:
	UPROPERTY(EditAnywhere, BlueprintReadwrite, Category = MovementInfo, meta = (AllowPrivateAccess = "true"))
	float CurForwardMoveInputValue;
	UPROPERTY(EditAnywhere, BlueprintReadwrite, Category = MovementInfo, meta = (AllowPrivateAccess = "true"))
	float CurRightMoveInputValue;

	void InitCurInputValue();

public:
	float GetCurForwardMoveInputValue() { return CurForwardMoveInputValue; }
	float GetCurRightMoveInputValue() { return CurRightMoveInputValue; }


	// 대쉬(대시) 정보
private:
	UPROPERTY(EditAnywhere, BlueprintReadwrite, Category = MovementInfo, meta = (AllowPrivateAccess = "true"))
	UNiagaraComponent* NSComponent;
	UPROPERTY(EditAnywhere, BlueprintReadwrite, Category = Info, meta = (AllowPrivateAccess = "true"))
	UNiagaraSystem* NS_DashTrail;


	// 그래플링 훅 관련 정보
private:
	UPROPERTY(VisibleDefaultsOnly, BlueprintReadOnly, Category = AnimMontage, Meta = (AllowPrivateAccess = true))
	class UCableComponent* CC_GrapplingHook_Rope;
	UPROPERTY(EditAnywhere, BlueprintReadwrite, Category = Info, meta = (AllowPrivateAccess = "true"))
	TSubclassOf<AGrapplingHook> GrapplingHookClass;
	UPROPERTY(EditAnywhere, BlueprintReadwrite, Category = Info, meta = (AllowPrivateAccess = "true"))
	AGrapplingHook* GrapplingHook_Body;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = CharacterInfo, meta = (AllowPrivateAccess = "true"))
	float GrapplingHook_Range;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = CharacterInfo, meta = (AllowPrivateAccess = "true"))
	float GrapplingHook_TotalActorMoveTime;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = CharacterInfo, meta = (AllowPrivateAccess = "true"))
	FVector GrapplingHook_StartLoc;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = CharacterInfo, meta = (AllowPrivateAccess = "true"))
	FVector GrapplingHook_EndLoc;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = CharacterInfo, meta = (AllowPrivateAccess = "true"))
	FVector GrapplingHook_ActorStartLoc;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = CharacterInfo, meta = (AllowPrivateAccess = "true"))
	FVector GrapplingHook_ActorEndLoc;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = CharacterInfo, meta = (AllowPrivateAccess = "true"))
	FTimerHandle TimerHandle_MoveGrapplingHookActor;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = CharacterInfo, meta = (AllowPrivateAccess = "true"))
	float GrapplingHook_HookActorCurMoveTime;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = CharacterInfo, meta = (AllowPrivateAccess = "true"))
	float GrapplingHook_HookActorMaxMoveTime = 0.2f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = CharacterInfo, meta = (AllowPrivateAccess = "true"))
	bool IsGrapplingHookMoveActive = false;


public:
	void TimerHandleFunc_RunGrapplingHookActorMove();
	void GrapplingHookActorMove();
	void SetShowGrapplingHookActors(bool _Value);
	void SetIsGrapplingHookMoveActive(bool _Value) { IsGrapplingHookMoveActive = _Value; }
	bool GetIsGrapplingHookMoveActive() { return IsGrapplingHookMoveActive; }


	// 카메라 줌인 줌아웃 관련
private:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Camera, meta = (AllowPrivateAccess = "true"))
	float CameraBoomLength_Aim;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Camera, meta = (AllowPrivateAccess = "true"))
	float CameraBoomLength_Origin;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Camera, meta = (AllowPrivateAccess = "true"))
	float CameraBoomLengthChangeToAimTime_Cur;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Camera, meta = (AllowPrivateAccess = "true"))
	float CameraBoomLengthChangeToOriginTime_Cur;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Camera, meta = (AllowPrivateAccess = "true"))
	float CameraBoomLengthChangeTime_Total;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Camera, meta = (AllowPrivateAccess = "true"))
	FTimerHandle TimerHandle_AimStart;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Camera, meta = (AllowPrivateAccess = "true"))
	FTimerHandle TimerHandle_AimEnd;


public:
	void ChangeCameraBoomLength_Aim();
	void ChangeCameraBoomLength_Origin();

	void TimerHandleFunc_AimStart();
	void TimerHandleFunc_AimEnd();


	// 애니메이션 변수들
private:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Camera, meta = (AllowPrivateAccess = "true"))
	TMap<FName, UAnimMontage*> AnimMontages;


public:
	float MyPlayAnimMontage(const FName _MontageName);


public:
	void TestFunction();

	UFUNCTION(BlueprintCallable)
	AMyPlayerController* GetMyPlayerController() { return MyPlayerController; }

	void SetState(EPLAYER_STATE _Value);
	EPLAYER_STATE GetState() { return CurState; }
	void SetEquipState(EEQUIPMENT_STATE _Value);
	EEQUIPMENT_STATE GetEquipState() { return Cur_Equip; };

	void SetWeapon(AAllWeaponBase* _Value);
	AAllWeaponBase* GetWeapon();
	AWeapon_PlayerCharacterSword* GetWeaponMelee();

	void SetShowWeapons(const bool ShowRangeWeapon = true, const bool ShowMeleeWeapon = false);

	bool GetAiming() { return IsAiming; }

	float GetAnimationLength(FName _MontageName);


protected:
	void Dead(FVector _AttackerLocation, bool _IsRandomPlayDeathAnim) override;
	UFUNCTION(BlueprintCallable)
	void Revive(bool _IsRecoverHP, bool _IsInitAllBuffs);


private:
	void Fire();
	void Attack_Melee();
	void AimStart();
	void AimStop();
	void WeaponReload();
	void Dash();
	void PlayGrapplingHookAction();


public:
	void GrapplingHook_CharacterMove();


public:
	UFUNCTION(BlueprintCallable)
	void EquipWeapon(TSubclassOf<AAllWeaponBase> _WeaponClass);


private:
	FVector MyLineTraceSingle();
	// 유도 미사일 타겟 지정에 쓰임
	UPrimitiveComponent* MyLineTraceSingle_ReturnPrimitiveComponent();
	FVector SphereTrace_GrapplingHook();


public:
	void CalculateCurHPWithDamage(const int _Damage, const FVector _AttackerLoc, const FVector _AttackerUpVector, const FVector _AttackerRightVector) override;
	void UIHPBarUpdate();


	//근접 공격 관련
private:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = MeleeAttack, meta = (AllowPrivateAccess = "true"))
	bool CanUseMeleeAttack;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = MeleeAttack, meta = (AllowPrivateAccess = "true"))
	FTimerHandle TimerHandle_MeleeAttackCoolTime;


public:
	void TimerHandleFunc_InitMeleeAttackCoolTime(const float AnimLength);
	void InitMeleeAttackCoolTime();
	UFUNCTION(BlueprintCallable)
	void SetVisibilityMeleeWeapon(bool _Value);
	UFUNCTION(BlueprintCallable)
	void SetVisibilityRangeWeapon(bool _Value);


	// 대쉬 관련
private:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Dash, meta = (AllowPrivateAccess = "true"))
	float DashCoolTime;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Dash, meta = (AllowPrivateAccess = "true"))

	bool CanUseDash;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Dash, meta = (AllowPrivateAccess = "true"))
	FTimerHandle TimerHandle_DashCoolTime;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Dash, meta = (AllowPrivateAccess = "true"))
	FTimerHandle TimerHandle_StopDashTimer;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Dash, meta = (AllowPrivateAccess = "true"))
	float StopDashTime;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Dash, meta = (AllowPrivateAccess = "true"))
	FTimerHandle TimerHandle_DashInvincibleTimer;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Dash, meta = (AllowPrivateAccess = "true"))
	float DashInvincibleTime = 0.0f;


public:
	void TimerHandleFunc_InitDashCoolTime();
	void InitDashCoolTime();
	void TimerHandleFunc_StopDashTimer();
	void StopDashTimer();

	void TimerHandleFunc_RunDashInvincibleTimer();
	void DashInvincibleTimer();


public:
	void SetMotionWarpingTarget(const AActor* _Target, FVector _Offset, bool _FollowTarget) override;


public:
	void SetActiveNSComponent(const bool _Value);
	void SetNiagaraComponentAsset(const UNiagaraSystem* _Value);
	UNiagaraComponent* GetNiagaraComponent();


	// 아이템 상호작용 관련
private:
	UPROPERTY()
	AAllItemBase* InteractedItem;


public:
	UFUNCTION(BlueprintCallable)
	AAllItemBase* GetInteractedItem() { return InteractedItem; }
	UFUNCTION(BlueprintCallable)
	void SetInteractedItem(AAllItemBase* _Item);


protected:
	void UseInteractedItem();


	// 버프 시스템 관련
public:
	void ApplyBuffData(EBUFFTYPE _BuffType, float _BuffValue) override;
	void ClearAllBuffs();

protected:
	TArray<UAC_AllBuffBase*> Arr_Buffs;


	// 점수 시스템 관련
public:
	UFUNCTION(BlueprintCallable)
	int32 GetScore();
	UFUNCTION(BlueprintCallable)
	void SetScore(int32 _Value);
	UFUNCTION(BlueprintCallable)
	void AddScore(int32 _Value);


	// 조작 관련
protected:
	void Move(const FInputActionValue& Value);
	void Look(const FInputActionValue& Value);
	void Jump();


protected:
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;


public:
	FORCEINLINE class USpringArmComponent* GetCameraBoom() const { return CameraBoom; }
	FORCEINLINE class UCameraComponent* GetFollowCamera() const { return FollowCamera; }
};
