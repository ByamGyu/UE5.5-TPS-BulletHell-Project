#pragma once

#include "EngineMinimal.h"
#include "GameFramework/Actor.h"
#include "MonsterDropScoreActor.generated.h"

class UProjectileMovementComponent;
class USoundManagerSubsystem;
class UEffectManagerSubsystem;
class UNiagaraComponent;
class UNiagaraSystem;



UCLASS()
class UE5_BULLETHELL_API AMonsterDropScoreActor : public AActor
{
	GENERATED_BODY()
	

public:
	AMonsterDropScoreActor();


protected:
	virtual void BeginPlay() override;


protected:
	// 컴포넌트들
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite)
	UProjectileMovementComponent* ProjectileMovementComponent;
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite)
	UParticleSystemComponent* PSComponent_Body; // 몸체 표현용

	// 지형지물 및 플레이어 점수 주는 타이밍 감지용
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite)
	USphereComponent* CollisionComponent1;
	// 플레이어 감지용
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite)
	USphereComponent* CollisionComponent2;

	// 서브시스템들
	UPROPERTY()
	USoundManagerSubsystem* SoundManagerSubsystem;
	UPROPERTY()
	UEffectManagerSubsystem* EffectManagerSubsystem;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 Score; // 점수
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite)
	AActor* TargetActor; // 유도 대상

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int ActiveTime;
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite)
	FTimerHandle TimerHandle_DeActive;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite)
	bool IsActive;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool IsDetectPlayer;


public:
	void SetScore(int32 _Value) { Score = _Value; }
	int32 GetScore() { return Score; }

	void SetHomingValue(AActor* _TargetActor, float _Speed, float _HomingPower);

	void TimerHandleFunc_RunDeActiveTimer();
	void DeActive();

	void SetActive(bool _IsActive, FName _Collision1Name, FName _Collision2Name);

	void SetActiveTime(int _Value);

	bool GetIsActive() { return IsActive; }
	void SetIsActive(bool _Value) { IsActive = _Value; }


protected:
	// 플레이어나 지형지물에 닿으면 실행하는 로직
	UFUNCTION()
	void OnCollisionComponent1BeginOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

	// 플레이어 감지하면 호밍 설정하는 콜리전
	UFUNCTION()
	void OnCollisionComponent2BeginOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);
};
