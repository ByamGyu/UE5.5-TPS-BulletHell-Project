#pragma once

#include "CoreMinimal.h"
#include "AllMonsterAnimInstanceBase.h"
#include "Turret1AnimInstance.generated.h"

class AEnemy_Turret1;



UCLASS()
class UE5_BULLETHELL_API UTurret1AnimInstance : public UAllMonsterAnimInstanceBase
{
	GENERATED_BODY()
	

public:
	UTurret1AnimInstance();


	virtual void NativeInitializeAnimation() override;
	virtual void NativeUpdateAnimation(float DeltaSeconds) override;



private:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Character, Meta = (AllowPrivateAccess = true))
	bool OpenPanel;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Character, Meta = (AllowPrivateAccess = true))
	bool IsTargetExist;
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
	float TurretDamage; // 터렛의 공격력이 아니라 체력 비율을 의미함(심지어 0이 풀피, 1이 체력 다 까인것)

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Character, Meta = (AllowPrivateAccess = true))
	FVector TargetLocation;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Character, Meta = (AllowPrivateAccess = true))
	FRotator TargetLookAtRotation;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Character, Meta = (AllowPrivateAccess = true))
	int Tower_Variation;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Character, Meta = (AllowPrivateAccess = true))
	int HitVariation;



private:
	UFUNCTION()
	void AnimNotify_InitFire();
	UFUNCTION()
	void AnimNotify_Fire();
	UFUNCTION()
	void AnimNotify_FireHoming();
	UFUNCTION()
	void AnimNotify_SetActiveFalse();
};
