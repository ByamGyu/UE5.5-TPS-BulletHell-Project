#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimNotifies/AnimNotifyState.h"
#include "GameFramework/Character.h"
#include "PlayerAttackMeleeNotifyState.generated.h"

class APlayerCharacter;
//class AWeapon_Sword;



UCLASS()
class UE5_BULLETHELL_API UPlayerAttackMeleeNotifyState : public UAnimNotifyState
{
	GENERATED_BODY()


public:
	UPlayerAttackMeleeNotifyState();

	virtual void NotifyBegin(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, float TotalDuration) override;
	virtual void NotifyTick(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, float FrameDeltaTime) override;
	virtual void NotifyEnd(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation) override;


private:
	UPROPERTY()
	TArray<AActor*> arrHittedResults; // 맞은 액터 중복 방지를 위한 배열
	UPROPERTY()
	ACharacter* Owner;
	UPROPERTY()
	UWorld* World;
	UPROPERTY()
	float Damage;
	UPROPERTY(EditAnywhere, BlueprintReadwrite, meta = (AllowPrivateAccess = "true"))
	float DamageMultiply;
};
