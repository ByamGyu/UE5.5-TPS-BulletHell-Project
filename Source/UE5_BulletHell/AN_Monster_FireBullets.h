#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimNotifies/AnimNotify.h"
#include "AllBulletBase.h"
#include "AN_Monster_FireBullets.generated.h"

class UObjectPoolSubsystem;



UCLASS()
class UE5_BULLETHELL_API UAN_Monster_FireBullets : public UAnimNotify
{
	GENERATED_BODY()
	

public:
	UAN_Monster_FireBullets();


public:
	virtual void Notify(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation) override;


public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TSubclassOf<AAllBulletBase> BulletClass;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float BulletSpeed = 1000.0f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float DamageMultiply = 1.0f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float LifeTime = 10.0f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FName CollisionName;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FName FireSocketName;
};
