#include "ANS_PlayerCharacterMeleeAttack.h"
#include "AllMonsterBase.h"
// #include <Engine/Engine.h>

#include "Weapon_PlayerCharacterSword.h"



UANS_PlayerCharacterMeleeAttack::UANS_PlayerCharacterMeleeAttack()
{
	DamageMultiply = 1.0f;

	DrawDebugInfo.IsDrawDebug = false;
	DrawDebugInfo.DrawDebugTime = 0.2f;
}

void UANS_PlayerCharacterMeleeAttack::NotifyBegin(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, float TotalDuration)
{
	arr_HittedActorInfo.Empty();
	arr_SocketLocDatas.Empty();
	Owner = nullptr;


	APlayerCharacter* tmpOwner = Cast<APlayerCharacter>(MeshComp->GetOwner());
	if (tmpOwner != nullptr)
	{
		Owner = tmpOwner;
		OwnerDamage = Owner->GetDamage();
		OwnerWeapon = Owner->GetWeaponMelee();
	}

	World = MeshComp->GetWorld();
}

void UANS_PlayerCharacterMeleeAttack::NotifyTick(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, float FrameDeltaTime)
{
	// World 2중 확인
	if (World == nullptr)
	{
		World = MeshComp->GetWorld();

		if (World == nullptr)
		{
			if (GEngine != nullptr) GEngine->AddOnScreenDebugMessage(-1, 2, FColor::Red, TEXT("ANS_MeleeAttack::NotifyTick(): World is nullptr"));
			return;
		}
	}

	// 틱마다 비워주기
	arr_SocketLocDatas.Empty();

	// 피격 당한 액터들 초기화 시간 확인하고 계산하기
	if (arr_HittedActorInfo.IsEmpty() == false)
	{
		for (int i = 0; i < arr_HittedActorInfo.Num(); i++)
		{
			float tmpTime = arr_HittedActorInfo[i].TimeAfterHit;

			if (tmpTime >= ReHitableTime)
			{
				arr_HittedActorInfo.RemoveAt(i);
			}
			else
			{
				arr_HittedActorInfo[i].TimeAfterHit += FrameDeltaTime;
			}
		}
	}
	

	// 현재 애니메이션 프레임 기준 위치 정보 및 콜리전 두께 정보 가져오기
	if (Owner != nullptr && OwnerWeapon != nullptr)
	{
		FSTR_MeleeAttackSocketLocationInfo tmpLocInfo;

		for (int i = 0; i < arr_SocketDatas.Num(); i++)
		{
			// 플레이어의 근접 무기가 스태틱메시를 사용하는가?
			if (OwnerWeapon->GetSMesh() != nullptr)
			{
				tmpLocInfo.SocketLoc_Start = OwnerWeapon->GetSMesh()->GetSocketLocation(arr_SocketDatas[i].SocketName_Start);
				tmpLocInfo.SocketLoc_End = OwnerWeapon->GetSMesh()->GetSocketLocation(arr_SocketDatas[i].SocketName_End);
			}
			//// 플레이어의 근접 무기가 스켈레탈메시를 사용하는가?
			//else if (OwnerWeapon->GetMesh() != nullptr)
			//{
			//	tmpLocInfo.SocketLoc_Start = OwnerWeapon->GetMesh()->GetSocketLocation(arr_SocketDatas[i].SocketName_Start);
			//	tmpLocInfo.SocketLoc_End = OwnerWeapon->GetMesh()->GetSocketLocation(arr_SocketDatas[i].SocketName_End);
			//}

			tmpLocInfo.Collision_Radius = arr_SocketDatas[i].Collision_Radius;

			arr_SocketLocDatas.Add(tmpLocInfo);
		}
	}

	FSTR_MeleeAttackSocketLocationInfo tmpInfo;
	FVector tmpStartLoc;
	FVector tmpEndLoc;
	FVector tmpCapsuleDir;
	float tmpRadius;
	float tmpHalfHeight;
	FCollisionShape tmpShape;	
	FCollisionQueryParams tmpParam;
	tmpParam.AddIgnoredActor(Owner);
	
	for (int i = 0; i < arr_SocketLocDatas.Num(); i++)
	{
		tmpInfo = arr_SocketLocDatas[i];

		tmpStartLoc = tmpInfo.SocketLoc_Start;
		tmpEndLoc = tmpInfo.SocketLoc_End;
		tmpRadius = tmpInfo.Collision_Radius;
		tmpHalfHeight = FVector::Distance(tmpStartLoc, tmpEndLoc) * 0.5f;
		tmpShape = FCollisionShape::MakeCapsule(tmpRadius, tmpHalfHeight);
		tmpCapsuleDir = (tmpEndLoc - tmpStartLoc).GetSafeNormal();
		FQuat tmpRotation = FRotationMatrix::MakeFromZ(tmpCapsuleDir).ToQuat();

		TArray<FHitResult> HitResult;
		bool bHit = World->SweepMultiByChannel(
			HitResult,
			tmpStartLoc,
			tmpEndLoc,
			tmpRotation,
			CollisionChannel,
			tmpShape,
			tmpParam
		);

		// 피격 당한 모든 액터 저장하기
		if (HitResult.IsValidIndex(0) == true)
		{
			for (int j = 0; j < HitResult.Num(); j++)
			{
				AActor* tmpActor = HitResult[j].GetActor();
				if (IsValid(tmpActor))
				{
					bool IsAlreadyHit = arr_HittedActorInfo.ContainsByPredicate(
						[tmpActor](const FSTR_ANSMeleeAttackHittedActorInfo& _Info)
						{
							return _Info.HittedActor == tmpActor;
						}
					);

					if (IsAlreadyHit == false)
					{
						FSTR_ANSMeleeAttackHittedActorInfo NewInfo;
						NewInfo.HittedActor = tmpActor;
						NewInfo.TimeAfterHit = 0.0f;

						arr_HittedActorInfo.Add(NewInfo);
					}
				}
			}
		}

		// 디버그 그리기
		if (DrawDebugInfo.IsDrawDebug == true)
		{
			if (bHit == true)
			{
				DrawDebugCapsule(
					World,
					(tmpStartLoc + tmpEndLoc) * 0.5f,
					tmpHalfHeight,
					tmpRadius,
					tmpRotation,
					FColor::Green,
					false,
					DrawDebugInfo.DrawDebugTime
				);
			}
			else
			{
				DrawDebugCapsule(
					World,
					(tmpStartLoc + tmpEndLoc) * 0.5f,
					tmpHalfHeight,
					tmpRadius,
					tmpRotation,
					FColor::Red,
					false,
					DrawDebugInfo.DrawDebugTime
				);
			}
		}
	}

	// 몬스터 클래스 대미지 입히기
	for (int i = 0; i < arr_HittedActorInfo.Num(); i++)
	{
		AAllMonsterBase* tmpMonster = Cast<AAllMonsterBase>(arr_HittedActorInfo[i].HittedActor);
		float tmpOwnerDamageMultiply = Owner->GetDamageMultiply();

		if (IsValid(tmpMonster) && arr_HittedActorInfo[i].TimeAfterHit <= 0.0f)
		{
			if (tmpMonster->GetCurHP() > 0.0f)
			{
				float tmpDamage = OwnerDamage * tmpOwnerDamageMultiply * DamageMultiply;
				FVector tmpUpVec = tmpMonster->GetActorUpVector();
				FVector tmpRightVec = tmpMonster->GetActorRightVector();

				tmpMonster->CalculateCurHPWithDamage(-tmpDamage, Owner->GetActorLocation(), tmpUpVec, tmpRightVec);
			}
		}
	}
}

void UANS_PlayerCharacterMeleeAttack::NotifyEnd(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation)
{
}
