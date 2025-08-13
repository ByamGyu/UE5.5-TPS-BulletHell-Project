#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimNotifies/AnimNotify.h"
#include "AllBulletBase.h"
#include "AN_Monster_SpiralPattern.generated.h"

class UObjectPoolSubsystem;



UCLASS()
class UE5_BULLETHELL_API UAN_Monster_SpiralPattern : public UAnimNotify
{
	GENERATED_BODY()
	

public:
	UAN_Monster_SpiralPattern();


public:
	virtual void Notify(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation) override;


public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TSubclassOf<AAllBulletBase> BulletClass;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FName CollisionName;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FName FireSocketName;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int BulletNums = 1;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float BulletSpeed = 1000.0f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool IsBulletTrailOn;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float BulletTrailLifeTime = 0.5f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float BulletTrailWidth = 15.0f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float DamageMultiply = 1.0f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float LifeTime = 10.0f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float RollDegree = 0.0f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FVector LocationOffSet = FVector::ZeroVector;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FVector BulletScale = FVector(1.0f, 1.0f, 1.0f);
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool IsTargetingToTarget = false;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float StartRadius = 0.0f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float EndRadius = 0.0f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float AngleMultiply = 1.0f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float LineSpace = 0.0f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool CanDodge = true;
};
