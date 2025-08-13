#pragma once

#include "CoreMinimal.h"
#include "AllMonsterBase.h"
#include "Enemy_Turret1.generated.h"



UCLASS()
class UE5_BULLETHELL_API AEnemy_Turret1 : public AAllMonsterBase
{
	GENERATED_BODY()
	

public:
	AEnemy_Turret1();


protected:
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;


private:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Character, Meta = (AllowPrivateAccess = true))
	FVector TargetJustBeforeLoc;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Character, Meta = (AllowPrivateAccess = true))
	FVector TargetLerpLoc;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Character, Meta = (AllowPrivateAccess = true))
	float CurRotatLerpCalculTime;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Character, Meta = (AllowPrivateAccess = true))
	float MaxRotatLerpCalculTime;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Character, Meta = (AllowPrivateAccess = true))
	bool Aiming;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Character, Meta = (AllowPrivateAccess = true))
	bool OpenShield;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Character, Meta = (AllowPrivateAccess = true))
	bool IsHit;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Character, Meta = (AllowPrivateAccess = true))
	bool IsFiring;


	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Character, Meta = (AllowPrivateAccess = true))
	float DistanceToTarget;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Character, Meta = (AllowPrivateAccess = true))
	float TurretDamage; // 터렛 공격력이 아니라 체력 비율을 의미함(0이 풀피, 1이 제로)
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Character, Meta = (AllowPrivateAccess = true))
	float BulletSpeed;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Character, Meta = (AllowPrivateAccess = true))
	FRotator TargetLookAtRotation;


public:
	void Fire();
	void FireHoming();

	// 상태 관련 함수
	void SetAiming(bool _Value);
	bool GetAiming() { return Aiming; }
	void SetOpenShield(bool _Value) { OpenShield = _Value; }
	bool GetOpenShield() { return OpenShield; }
	void SetIsHit(bool _Value) { IsHit = _Value; }
	bool GetIsHit() { return IsHit; }
	void SetIsFiring(bool _Value) { IsFiring = _Value; }
	bool GetIsFiring() { return IsFiring; }

	void SetCurHP(const int _Value) override;
	void CalculateCurHPWithDamage(const int _Damage, const FVector _AttackerLoc, const FVector _AttackerUpVector, const FVector _AttackerRightVector) override;

	void CalculDistanceToTargetActor();
	float GetDistanceToTargetActor() { return DistanceToTarget; }
	FVector GetTargetActorLocation() { return TargetLastLoc; }
	void SetTargetActorJustBeforeLocation(FVector _Value) { TargetJustBeforeLoc = _Value; }
	void CalculTargetActorLocation(float _DeltaTime);
	FVector GetTargetActorLerpLocation() { return TargetLerpLoc; }

	// 패턴 관련 함수 (상태 관련 함수 조합해서 실행하기)
	void AimingTargetActor();
	void FireToTargetActor(); // 실제 공격1(단발 사격)


	void Dead(const FVector _AttackerLocation = FVector(-1.0f, -1.0f, -1.0f), bool _IsRandomPlayDeathAnim = false) override;
	void PlayDeathAnimation(const FVector _AttackerLocation = FVector(-1.0f, -1.0f, -1.0f), bool _IsRandomPlayDeathAnim = false) override;

	virtual void SetActive(const bool _Value) override;
};