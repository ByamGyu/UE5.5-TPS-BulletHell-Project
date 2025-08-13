#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimNotifies/AnimNotify.h"
#include "AllBulletBase.h"
#include "AN_Monster_SpawnAOERing.generated.h"

class UObjectPoolSubsystem;



UCLASS()
class UE5_BULLETHELL_API UAN_Monster_SpawnAOERing : public UAnimNotify
{
	GENERATED_BODY()
	

public:
	UAN_Monster_SpawnAOERing();


protected:
	virtual void Notify(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation) override;


public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float DamageMultiply = 1.0f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float LifeTime = 10.0f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FVector ChangeScale3DRatio = FVector(0.013f, 0.013f, 0.0065f); // FVector(0.013f, 0.013f, 0.0065f)
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FName FireSocketName;
};
