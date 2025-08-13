#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimNotifies/AnimNotify.h"

#include "Engine/EngineTypes.h"
#include "STR_ANSMeleeAttackHittedActorInfo.h"
#include "STR_MeleeAttackSocketInfo.h"
#include "STR_DrawDebugInfo.h"

#include "AN_EnemyCharacterAOEAttack.generated.h"



class AAllMonsterBase;


UCLASS()
class UE5_BULLETHELL_API UAN_EnemyCharacterAOEAttack : public UAnimNotify
{
	GENERATED_BODY()
	

public:
	UAN_EnemyCharacterAOEAttack();


protected:
	virtual void Notify(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation) override;


public:
	// 여기서만 쓰는 정보들
	UPROPERTY()
	AAllMonsterBase* Owner;
	UPROPERTY()
	float OwnerDamage;
	UPROPERTY()
	UWorld* World;
	UPROPERTY()
	TArray<FSTR_ANSMeleeAttackHittedActorInfo> arr_HittedActorInfo; // 맞은 액터 중복 방지를 위한 배열

	// 노티파이에서 설정하는 정보들
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FSTR_MeleeAttackSocketInfo SocketLocData;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float DamageMultiply;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FSTR_DrawDebugInfo DrawDebugInfo;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TEnumAsByte<ECollisionChannel> CollisionChannel = ECC_Visibility;
};
