#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimNotifies/AnimNotify.h"
#include "AllBulletBase.h"

#include "AN_Monster_FireBullets_HighAngle.generated.h"

class UObjectPoolSubsystem;



UCLASS()
class UE5_BULLETHELL_API UAN_Monster_FireBullets_HighAngle : public UAnimNotify
{
	GENERATED_BODY()
	

public:
	UAN_Monster_FireBullets_HighAngle();


public:
	virtual void Notify(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation) override;


public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TSubclassOf<AAllBulletBase> BulletClass;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float DamageMultiply = 1.0f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float LifeTime = 10.0f;
	// 1에 가까울수록 직사
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float ArcParam = 0.7f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FName CollisionName;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FName FireSocketName;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool DrawDebugLine = false;
};
