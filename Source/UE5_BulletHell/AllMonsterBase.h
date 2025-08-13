#pragma once

#include "CoreMinimal.h"
#include "AllCharacterBase.h"

#include "define.h"
#include "ObjectPoolSubsystem.h"
#include "Engine/DataTable.h"
#include "STR_MonsterInfo.h"

#include "AllMonsterBase.generated.h"

class UAC_BulletSpawner;
class UWidgetComponent;
class UUI_MonsterHPBar;
class AMonsterSpawner;


DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnMontageFinishedSignature, bool, bInterrupted);



UCLASS()
class UE5_BULLETHELL_API AAllMonsterBase : public AAllCharacterBase
{
	GENERATED_BODY()
	

public:
	AAllMonsterBase();


protected:
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;


protected:
	UPROPERTY(EditAnywhere, BlueprintReadwrite, Category = Info, meta = (AllowPrivateAccess = "true"))
	EENEMY_STATE CurState;
	UPROPERTY(EditAnywhere, BlueprintReadwrite, Category = Character, Meta = (AllowPrivateAccess = true))
	AActor* Target;
	UPROPERTY(EditAnywhere, BlueprintReadwrite, Category = Character, Meta = (AllowPrivateAccess = true))
	FVector TargetLastLoc;

	
	UPROPERTY(EditAnywhere, BlueprintReadwrite, Category = Character, Meta = (AllowPrivateAccess = true))
	float RangeAttackInterval;
	UPROPERTY(EditAnywhere, BlueprintReadwrite, Category = Character, Meta = (AllowPrivateAccess = true))
	float MeleeAttackInterval;
	UPROPERTY(EditAnywhere, BlueprintReadwrite, Category = Character, Meta = (AllowPrivateAccess = true))
	float MoveSpeed;

	UPROPERTY(EditAnywhere, BlueprintReadwrite, Category = Character, Meta = (AllowPrivateAccess = true))
	int32 Score;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Info, Meta = (AllowPrivateAccess = true))
	UNiagaraSystem* NS_SpawnEffect;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Info, Meta = (AllowPrivateAccess = true))
	UParticleSystem* PS_SpawnEffect;


	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Camera, meta = (AllowPrivateAccess = "true"))
	TMap<FName, UAnimMontage*> AnimMontages;

	// 서브시스템들
	UPROPERTY()
	UObjectPoolSubsystem* ObjectPoolSubsystem;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Info, Meta = (AllowPrivateAccess = true))
	UAC_BulletSpawner* BulletSpawner;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite)
	UWidgetComponent* WidgetComponent;
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite)
	UUI_MonsterHPBar* UI_MonsterHPBar;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite)
	AMonsterSpawner* MonsterSpawner;


	// 몬스터 정보 DT
public:
	UPROPERTY(EditAnywhere, BlueprintReadwrite, Category = Character, Meta = (AllowPrivateAccess = true))
	FName MonsterName;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UDataTable* DT_MonsterInfo;


	// 몬스터 정보 DT관련 함수들
public:
	UDataTable* GetMonsterDT();


public:
	UFUNCTION(BlueprintCallable, Category = "AllMonsterBase")
	void SetState(EENEMY_STATE _Value);
	UFUNCTION(BlueprintCallable, Category = "AllMonsterBase")
	EENEMY_STATE GetState() { return CurState; }

	UFUNCTION(BlueprintCallable, Category = "AllMonsterBase")
	void SetTarget(AActor* _Value);
	AActor* GetTarget() { return Target; }

	void SetRangeAttackInterval(float _Value);
	float GetRangeAttackInterval() { return RangeAttackInterval; }
	void SetMeleeAttackInterval(float _Value);
	float GetMeleeAttackDelay() { return MeleeAttackInterval; }

	void SetMoveSpeed(float _Value);
	float GetMoveSpeed() { return MoveSpeed; }

	void SetScore(int32 _Value);
	int32 GetScore() { return Score; }

	void CalculateCurHPWithDamage(const int _Damage, const FVector _AttackerLoc, const FVector _AttackerUpVector, const FVector _AttackerRightVector) override;

	UFUNCTION(BlueprintCallable, Category = "AllMonsterBase")
	void SetActive(const bool _Value) override;

	// Dead() 구현은 자식 클래스에서 하는 걸로(부모 내용은 애니메이션 정지, 인공지능 비활성화)
	virtual void Dead(const FVector _AttackerLocation, bool _IsRandomPlayDeathAnim) override;
	virtual void PlayDeathAnimation(const FVector _AttackerLocation = FVector(-1.0f, -1.0f, -1.0f), bool _IsRandomPlayDeathAnim = false);

	UAC_BulletSpawner* GetBulletSpawner();

	float MyPlayAnimMontageByName(const FName _MontageName, const float _PlayRate);
	float MyPlayAnimMontage(UAnimMontage* _Montage, const float _PlayRate);

	void InitAllAnimMontages();

	void SetMotionWarpingTarget(const AActor* _Target, FVector _Offset, bool _FollowTarget) override;
	void SetMotionWarpingLoc(const FVector _Location, FVector _Offset) override;

	// 몬스터 바로 위에 뜨는 작은 HPBar
	void IsUseMonsterHPBar(bool _Value);

	// 몬스터 스포너 관련
	UFUNCTION(BlueprintCallable)
	void SetMonsterSpawner(AActor* _MonsterSpanwer);
	UFUNCTION(BlueprintCallable)
	AActor* GetMonsterSpawner();


	// 몬스터 BTT 공격 델리게이트 관련
public:	
	UPROPERTY(BlueprintAssignable)
	FOnMontageFinishedSignature OnAnimMontageEnded;
};
