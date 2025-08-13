#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimNotifies/AnimNotifyState.h"

#include "PlayerCharacter.h"
#include "STR_MeleeAttackSocketInfo.h"
#include "STR_MeleeAttackSocketLocationInfo.h"
#include "STR_DrawDebugInfo.h"
#include "STR_ANSMeleeAttackHittedActorInfo.h"

#include "ANS_PlayerCharacterMeleeAttack.generated.h"

class AAllWeaponBase;



UCLASS()
class UE5_BULLETHELL_API UANS_PlayerCharacterMeleeAttack : public UAnimNotifyState
{
	GENERATED_BODY()
	

public:
	UANS_PlayerCharacterMeleeAttack();

	virtual void NotifyBegin(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, float TotalDuration) override;
	virtual void NotifyTick(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, float FrameDeltaTime) override;
	virtual void NotifyEnd(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation) override;


public:
	UPROPERTY()
	UWorld* World;
	UPROPERTY()
	TArray<FSTR_ANSMeleeAttackHittedActorInfo> arr_HittedActorInfo; // 맞은 액터 중복 방지를 위한 배열
	UPROPERTY()
	APlayerCharacter* Owner;
	UPROPERTY()
	AAllWeaponBase* OwnerWeapon;

	// 캐릭터의 (현재)공격력
	UPROPERTY()
	float OwnerDamage;
	// 소켓 위치 정보
	UPROPERTY()
	TArray<FSTR_MeleeAttackSocketLocationInfo> arr_SocketLocDatas;

	// 캐릭터의 공격력 * DamageMultiply를 피해로 입힌다.
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float DamageMultiply;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float ReHitableTime;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TEnumAsByte<ECollisionChannel> CollisionChannel = ECC_Visibility;

	// 소켓 정보(위치 정보 제외)
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<FSTR_MeleeAttackSocketInfo> arr_SocketDatas;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FSTR_DrawDebugInfo DrawDebugInfo;
};
