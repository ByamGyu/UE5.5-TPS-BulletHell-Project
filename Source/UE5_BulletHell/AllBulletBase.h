#pragma once

#include "EngineMinimal.h"
#include "GameFramework/Actor.h"
#include "define.h"
#include "Engine/DataTable.h"
#include "STR_BulletInfo.h"
#include "STR_BulletDamageDecreasePerDistanceInfo.h"
#include "AllBulletBase.generated.h"

class UNiagaraComponent;
class UNiagaraSystem;
class UProjectileMovementComponent;
class USoundManagerSubsystem;
class UEffectManagerSubsystem;



UCLASS()
class UE5_BULLETHELL_API AAllBulletBase : public AActor
{
	GENERATED_BODY()
	
public:
	AAllBulletBase();

protected:
	virtual void BeginPlay() override;
	virtual void PostInitializeComponents() override;

public:
	virtual void Tick(float DeltaTime) override;


protected:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Info, meta = (AllowPrivateAccess = "true"))
	UStaticMeshComponent* Mesh;

	UPROPERTY(EditAnywhere, BlueprintReadwrite, Category = Info, meta = (AllowPrivateAccess = "true"))
	UProjectileMovementComponent* ProjectileMovementComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Info, meta = (AllowPrivateAccess = "true"))
	float DefaultDamage; // 기본 대미지(DT에 설정된 대미지)
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Info, meta = (AllowPrivateAccess = "true"))
	float Damage; // 발사할 때 따로 설정해줘야 함1
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Info, meta = (AllowPrivateAccess = "true"))
	float Speed; // 발사할 때 따로 설정해줘야 함2
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Info, meta = (AllowPrivateAccess = "true"))
	float LifeTime; // 발사할 때 따로 설정해줘야 함3

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Info, meta = (AllowPrivateAccess = "true"))
	FSTR_BulletDamageDecreasePerDistanceInfo DamageDecreaseInfo;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Info, meta = (AllowPrivateAccess = "true"))
	FName CollisionName = FName("NoCollision");

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Camera, meta = (AllowPrivateAccess = "true"))
	FTimerHandle TimerHandle_LifeTime;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Camera, meta = (AllowPrivateAccess = "true"))
	FTimerHandle TimerHandle_MoveToLocLerp;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Info, meta = (AllowPrivateAccess = "true"))
	bool IsActive; // 오브젝트 풀링에서 IsActive로 상태 판별하기 때문에 중요함!!!!!

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Info, meta = (AllowPrivateAccess = "true"))
	bool CanDodge = true;

	// 컴포넌트들
	UPROPERTY(EditAnywhere, BlueprintReadwrite, Category = Info, meta = (AllowPrivateAccess = "true"))
	UNiagaraComponent* NSComponent_Trail;
	UPROPERTY(EditAnywhere, BlueprintReadwrite, Category = Info, meta = (AllowPrivateAccess = "true"))
	UParticleSystemComponent* PSComponent_Body;

	// 서브시스템들
	UPROPERTY()
	USoundManagerSubsystem* SoundManagerSubsystem;
	UPROPERTY()
	UEffectManagerSubsystem* EffectManagerSubsystem;

	// 이펙트 변수
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Info, meta = (AllowPrivateAccess = "true"))
	UParticleSystem* PS_BulletBody;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Info, meta = (AllowPrivateAccess = "true"))
	UParticleSystem* PS_BulletTrail;
	UPROPERTY(EditAnywhere, BlueprintReadwrite, Category = Info, meta = (AllowPrivateAccess = "true"))
	UNiagaraSystem* NS_BulletTrail;

	// 콜리전
	UPROPERTY(EditAnywhere, BlueprintReadwrite, Category = Info, meta = (AllowPrivateAccess = "true"))
	USphereComponent* CollisionComponent;

	// 유도 관련 정보
	UPROPERTY(EditAnywhere, BlueprintReadwrite, Category = Info, meta = (AllowPrivateAccess = "true"))
	AActor* Target;

	// 거리별 대미지 감소 관련
	UPROPERTY()
	FVector FiredLocation = FVector::ZeroVector;



	// 탄환 정보 DT
protected:
	// 머티리얼 정보
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Info, meta = (AllowPrivateAccess = "true"))
	FString MeshMaterialInstPath;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Info, meta = (AllowPrivateAccess = "true"))
	UMaterialInstanceDynamic* MeshMaterialInst;


	UPROPERTY(EditAnywhere, BlueprintReadwrite, Category = Character, Meta = (AllowPrivateAccess = true))
	FName BulletName;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UDataTable* DT_BulletInfo;

	// 탄환 정보 DT관련 함수들
public:
	UDataTable* GetBulletDT();


	// 탄환 색상 및 Trail 설정 관련 함수들
public:
	virtual void ChangeMeshColor(FLinearColor _Color);
	virtual void SetBulletTrailOnOff(bool _Value);
	virtual void SetBulletTrailColor(FLinearColor _Color);
	virtual void SetBulletTrailLifeTime(float _Value = 0.25f);
	virtual void SetBulletTrailRibbonWidth(float _Value = 10.0f);


public:
	USphereComponent* GetCollisionComponent() { return CollisionComponent; }
	UProjectileMovementComponent* GetProjectileMovementComponent() { return ProjectileMovementComponent; }
	UNiagaraComponent* GetNiagaraComponent_Trail() { return NSComponent_Trail; }

	UStaticMeshComponent* GetMesh();

	UFUNCTION(BlueprintCallable, Category = "AllBulletBase")
	virtual void SetActive(bool _IsActive, FName _CollisionName);
	bool GetIsActive() { return IsActive; }

	FName GetCollisionName() { return CollisionName; }

	void SetDefaultDamage(float _Value);
	float GetDefaultDamage() { return DefaultDamage; }
	void SetDamage(float _Value);
	float GetDamage() { return Damage; }
	void SetSpeed(float _Value);
	float GetSpeed() { return Speed; }

	FName GetBulletName() { return BulletName; }

	void SetCanDodge(bool _Value) { CanDodge = _Value; }
	bool GetCanDodge() { return CanDodge; }

	// 콜리전 크기 설정
	void SetCollisionSize(float _Value = 10.0f);

	// 수명 관련
	void SetLifeTime(float _LifeTime);
	float GetLifeTime() { return LifeTime; }
	void TimerHandleFunc_DeActiveAfterLifeTime(float _LifeTime);

	// 특정 방향으로 탄환이 날아감
	void FireInDirection(const FVector& _Value);

	// 탄환 ArcParam값이 0일수록 곡사, 1이면 직사
	void HighAngleFire(const FVector& _StartLoc, const FVector& _DestLoc, const float& _ArcParam = 0.3f, bool _DrawDebugLine = false);
	
	

	// TEST 전용, 다 썼으면 지울 것(보스 탄환 클래스에서 사용할 거임)
public:
	UPROPERTY(EditAnywhere, BlueprintReadwrite, Category = Info, meta = (AllowPrivateAccess = "true"))
	float LerpMove_CurTime;
	UPROPERTY(EditAnywhere, BlueprintReadwrite, Category = Info, meta = (AllowPrivateAccess = "true"))
	float LerpMove_TotalTime;
	UPROPERTY(EditAnywhere, BlueprintReadwrite, Category = Info, meta = (AllowPrivateAccess = "true"))
	int LerpMove_FPS;
	UPROPERTY(EditAnywhere, BlueprintReadwrite, Category = Info, meta = (AllowPrivateAccess = "true"))
	float LerpMove_TimeInterval; // LerpMove_FPS에 의해 계산됨
	UPROPERTY(EditAnywhere, BlueprintReadwrite, Category = Info, meta = (AllowPrivateAccess = "true"))
	float LerpMove_MoveTimeRatio;
	UPROPERTY(EditAnywhere, BlueprintReadwrite, Category = Info, meta = (AllowPrivateAccess = "true"))
	FVector LerpMove_StartLoc;
	UPROPERTY(EditAnywhere, BlueprintReadwrite, Category = Info, meta = (AllowPrivateAccess = "true"))
	FVector LerpMove_EndLoc;
	UPROPERTY(EditAnywhere, BlueprintReadwrite, Category = Info, meta = (AllowPrivateAccess = "true"))
	bool LerpMove_IsMoving = false;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Info, meta = (AllowPrivateAccess = "true"))
	FTimerHandle LerpMove_TimerHandle;
	UPROPERTY(EditAnywhere, BlueprintReadwrite, Category = Info, meta = (AllowPrivateAccess = "true"))
	float LerpMove_GravityActiveTimeLatency = 2.5f; // TimerHandle 지연시간


	// 특정 위치까지 Lerp로 이동하는 함수
	void SetMoveToLocLerp(FVector _StartLoc, FVector _EndLoc, float _TotalTime, int _fps, float _GravityScale, bool _Active);
	// 특정 위치로 이동함
	void TimerHandleFunc_RunMoveToLocLerp();
	void MoveToLocLerp();
	void SetGravity();
	void LerpMove_SetGravityActiveTimeLatency(float _Value) { LerpMove_GravityActiveTimeLatency = _Value; }

	// 유도 대상 설정
	void SetHomingTarget(AActor* _TargetActor, float _HomingPower = 1000.0f);


protected:
	UFUNCTION()
	virtual void NotifyHit(class UPrimitiveComponent* MyComp, AActor* Other, class UPrimitiveComponent* OtherComp, bool bSelfMoved, FVector HitLocation, FVector HitNormal, FVector NormalImpulse, const FHitResult& Hit) override;
};
