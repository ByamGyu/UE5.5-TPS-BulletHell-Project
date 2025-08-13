#include "AN_EnemyCharacterAOEAttack.h"
#include "Animation/AnimInstance.h"
#include "Animation/AnimMontage.h"
#include "Components/SkeletalMeshComponent.h"
#include "AllMonsterBase.h"

#include "PlayerCharacter.h"



UAN_EnemyCharacterAOEAttack::UAN_EnemyCharacterAOEAttack()
{
	DamageMultiply = 1.0f;

	DrawDebugInfo.IsDrawDebug = false;
	DrawDebugInfo.DrawDebugTime = 2.0f;
}

void UAN_EnemyCharacterAOEAttack::Notify(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation)
{
	if (MeshComp == nullptr)
	{
		if (GEngine != nullptr) GEngine->AddOnScreenDebugMessage(-1, 1, FColor::Red, TEXT("AN_EnemyCharacterAOEAttack::Notify: Mesh Is Not Exist"));
		return;
	}

	AAllMonsterBase* tmpOwner = Cast<AAllMonsterBase>(MeshComp->GetOwner());
	if (tmpOwner != nullptr) Owner = tmpOwner;
	else
	{
		if (GEngine != nullptr) GEngine->AddOnScreenDebugMessage(-1, 1, FColor::Red, TEXT("AN_EnemyCharacterAOEAttack::Notify: Owner Is Not Exist"));
		return;
	}


	World = Owner->GetWorld();
	if (World == nullptr) return;

	if (MeshComp->DoesSocketExist(SocketLocData.SocketName_Start) == false ||
		MeshComp->DoesSocketExist(SocketLocData.SocketName_End) == false
		)
	{
		if(GEngine != nullptr) GEngine->AddOnScreenDebugMessage(-1, 1, FColor::Red, TEXT("AN_EnemyCharacterAOEAttack::Notify: Socket Not Exist"));
		return;
	}

	arr_HittedActorInfo.Empty();
	OwnerDamage = Owner->GetDamage();


	// 콜리전 판정하기
	FVector tmpStartLoc;
	FVector tmpEndLoc;
	FVector tmpCapsuleDir;
	float tmpRadius;
	float tmpHalfHeight;
	FCollisionShape tmpShape;
	FCollisionQueryParams tmpParam;
	tmpParam.AddIgnoredActor(Owner);

	
	tmpStartLoc = MeshComp->GetSocketLocation(SocketLocData.SocketName_Start);
	tmpEndLoc = MeshComp->GetSocketLocation(SocketLocData.SocketName_End);
	tmpRadius = SocketLocData.Collision_Radius;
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

	if (HitResult.IsValidIndex(0) == true)
	{
		for (int i = 0; i < HitResult.Num(); i++)
		{
			APlayerCharacter* tmpActor = Cast<APlayerCharacter>(HitResult[i].GetActor());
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

		for (int i = 0; i < arr_HittedActorInfo.Num(); i++)
		{
			APlayerCharacter* tmpPlayer = Cast<APlayerCharacter>(arr_HittedActorInfo[i].HittedActor);
			if (IsValid(tmpPlayer))
			{
				if (tmpPlayer->GetCurHP() > 0.0f)
				{
					float tmpDamage = OwnerDamage * DamageMultiply;
					FVector tmpUpVec = tmpPlayer->GetActorUpVector();
					FVector tmpRightVec = tmpPlayer->GetActorRightVector();

					tmpPlayer->CalculateCurHPWithDamage(-tmpDamage, Owner->GetActorLocation(), tmpUpVec, tmpRightVec);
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
