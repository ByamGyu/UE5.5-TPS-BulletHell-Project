#pragma once

#include "EngineMinimal.h"
#include "GameFramework/Actor.h"

#include "define.h"
#include "Engine/DataTable.h"
#include "STR_WeaponInfo.h"

#include "AllWeaponBase.generated.h"

class AAllBulletBase;
class UObjectPoolSubsystem;
class USoundManagerSubsystem;
class UEffectManagerSubsystem;
class APlayerCharacter;
class AMyPlayerController;



UCLASS()
class UE5_BULLETHELL_API AAllWeaponBase : public AActor
{
	GENERATED_BODY()
	

public:
	AAllWeaponBase();


protected:
	virtual void BeginPlay() override;


public:
	virtual void Tick(float DeltaTime) override;


protected:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Info, meta = (AllowPrivateAccess = "true"))
	APlayerCharacter* OwnerPlayer;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Info, meta = (AllowPrivateAccess = "true"))
	AMyPlayerController* OwnerController;


	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Info, meta = (AllowPrivateAccess = "true"))
	USkeletalMeshComponent* Mesh; // 스켈레탈 메시
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Info, meta = (AllowPrivateAccess = "true"))
	UStaticMeshComponent* SMesh; // 스테틱 메시

	// 무기 DT
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UDataTable* DT_WeaponInfo;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FName WeaponName;

	// 무기 타입
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Info, meta = (AllowPrivateAccess = "true"))
	EEQUIPMENT_STATE WeaponType;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Info, meta = (AllowPrivateAccess = "true"))
	FDataTableRowHandle DTRowHandle_AboutDTItemInfo;

	// 무기 탄환 정보
	UPROPERTY(EditAnywhere, BlueprintReadwrite, Category = Info_Bullet, meta = (AllowPrivateAccess = "true"))
	TSubclassOf<AAllBulletBase> BulletClass;



	// 근거리 무기에 사용 (수치 설정은 캐릭터가 장비할 때 혹은 캐릭터 버프 디버프 때마다)
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Info_Bullet, meta = (AllowPrivateAccess = "true"))
	float DamageMultiply;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Info_Bullet, meta = (AllowPrivateAccess = "true"))
	int MaxAmmo;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Info_Bullet, meta = (AllowPrivateAccess = "true"))
	int CurAmmo;

	// 무기 발사 관련 정보
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Info_Fire, meta = (AllowPrivateAccess = "true"))
	float ReloadTime;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Info_Fire, meta = (AllowPrivateAccess = "true"))
	float FireIntervalTime; // 발사 간격 (ex. 0.1 == 초당 10발)
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Info_Fire, meta = (AllowPrivateAccess = "true"))
	bool CanFire; // CannotFireTime이 0.0이면 true
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Info_Fire, meta = (AllowPrivateAccess = "true"))
	bool CanReload;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool CanImmediatelyReload = false;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Info_Fire, meta = (AllowPrivateAccess = "true"))
	float Dispersion; // 탄퍼짐 정도 (0.1만 넘어가도 파멸적으로 변함! 조심!)
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Info_Fire, meta = (AllowPrivateAccess = "true"))
	float Exponent; // 탄포집도

	// 이펙트 관련
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Info_Effect, meta = (AllowPrivateAccess = "true"))
	const USkeletalMeshSocket* Socket_MuzzleFlash;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Info_Effect, meta = (AllowPrivateAccess = "true"))
	FString NS_MuzzleFlash_Name;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Info_Effect, meta = (AllowPrivateAccess = "true"))
	FString PS_MuzzleFlash_Name;

	// IK 관련
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Info_IK, meta = (AllowPrivateAccess = "true"))
	const USkeletalMeshSocket* Socket_IKHandL;

	// 서브시스템들
	UPROPERTY()
	UObjectPoolSubsystem* ObjectPoolSubsystem;
	UPROPERTY()
	USoundManagerSubsystem* SoundManagerSubsystem;
	UPROPERTY()
	UEffectManagerSubsystem* EffectManagerSubsystem;

	// 각 무기 전용 아이콘 경로
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Info_IconPath, meta = (AllowPrivateAccess = "true"))
	FString IconPath_Weapon;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Info_IconPath, meta = (AllowPrivateAccess = "true"))
	FString IconPath_Crosshair_OutLine;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Info_IconPath, meta = (AllowPrivateAccess = "true"))
	FString IconPath_Crosshair_Dot;

	// 타이머핸들(발사 간격 조절)
	UPROPERTY()
	FTimerHandle TimerHandle_UpdateCanFire;

	// 타이머핸들(자동 재장전)
	UPROPERTY()
	FTimerHandle TimerHandle_SequentiallyReload;
	UPROPERTY()
	FTimerHandle TimerHandle_AutoReload;

	// 타이머핸들(즉시 재장전)
	UPROPERTY()
	FTimerHandle TimerHandle_SetCanImmediatelyReload;

	// 타이머핸들 (자동 재장전 타이머핸들을 일정 시간 이후에 실행시키는 타이머핸들)
	UPROPERTY()
	FTimerHandle TimerHandle_DelaySequentiallyReload;


	// 타이머핸들 관련 함수들
public:
	void TimerHandleFunc_UpdateCanFire();
	void UpdateCanFire();

	// 1발씩 빠르게 순차적 재장전 (발사 안하고 가만 있으면 실행)
	void TimerHandleFunc_RunsequentiallyReload();
	void RunsequentiallyReload();

	// 모두 재장전 (모든 탄 다 사용한 경우 실행)
	void TimerHandleFunc_RunAutoReload();
	void RunAutoReload();

	// 즉시 재장전
	void TimerHandleFunc_RunSetCanImmediatelyReload();
	void SetCanImmediatelyReload();

	// 순차적 재장전 딜레이로 실행하기
	void TimerHandleFunc_DelaySequentiallyReload();


public:
	void SetOwnerPlayerCharacter(AActor* _PlayerCharacter);
	APlayerCharacter* GetOwnerPlayerCharacter() { return OwnerPlayer; }

	void SetWeaponType(EEQUIPMENT_STATE _Value) { WeaponType = _Value; }
	EEQUIPMENT_STATE GetWeaponType() { return WeaponType; }

	USkeletalMeshComponent* GetMesh() { return Mesh; }
	UStaticMeshComponent* GetSMesh() { return SMesh; }

	UDataTable* GetWeaponDT();
	FDataTableRowHandle GetItemDataTableRowHandle();



	void SetDamageMultiply(int _Value) { DamageMultiply = _Value; }
	int GetDamageMultiply() { return DamageMultiply; }
	void AddDamageMultiply(int _Value);
	void SetMaxAmmo(int _Value) { MaxAmmo = _Value; }
	int GetMaxAmmo() { return MaxAmmo; }
	void SetCurAmmo(int _Value);
	void AddAmmo(int _Value);
	int GetCurAmmo() { return CurAmmo; }

	void SetReloadTime(float _Value) { ReloadTime = _Value; }
	float GetReloadTime() { return ReloadTime; }
	void SetFireIntervalTime(float _Value) { FireIntervalTime = _Value; }
	float GetFireIntervalTime() { return FireIntervalTime; }
	void SetCanFire(bool _Value) { CanFire = _Value; }
	bool GetCanFire() { return CanFire; }
	void SetCanImmediatelyReload(bool _Value) { CanImmediatelyReload = _Value; }
	bool GetCanImmediatelyReload() { return CanImmediatelyReload; }
	void SetDispersion(float _Value) { Dispersion = _Value; };
	float GetDispersion() { return Dispersion; }

	virtual void WeaponFire(FVector _ImpactLocation, bool _IsAiming, float _DamageMultiply);
	bool CheckImmediatelyReload();

	FString GetIconPathWeapon();
	FString GetIconPathCrosshair_OutLine();
	FString GetIconPathCrosshair_Dot();
};
