#include "AN_Monster_SpiralPattern.h"
#include "Animation/AnimInstance.h"
#include "Animation/AnimMontage.h"
#include "Components/SkeletalMeshComponent.h"
#include "AC_BulletSpawner.h"

#include "AllMonsterBase.h"



UAN_Monster_SpiralPattern::UAN_Monster_SpiralPattern()
{
}

void UAN_Monster_SpiralPattern::Notify(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation)
{
	if (MeshComp == nullptr) return;
	if (BulletClass == nullptr) return;


	AAllMonsterBase* tmpCharacter = Cast<AAllMonsterBase>(MeshComp->GetOwner());
	if (tmpCharacter != nullptr)
	{
		UAC_BulletSpawner* tmpBulletSpawner = tmpCharacter->GetBulletSpawner();
		if (tmpBulletSpawner != nullptr)
		{
			if (MeshComp->DoesSocketExist(FireSocketName) == false)
			{
				//if (GEngine != nullptr) GEngine->AddOnScreenDebugMessage(-1, 3, FColor::Red, TEXT("AN_Monster_SpiralPattern::Notify: Socket is Not Exist"));
				return;
			}

			FVector tmpSpawnLoc = MeshComp->GetSocketLocation(FireSocketName);
			FVector tmpDir;
			if (tmpCharacter->GetTarget() != nullptr && tmpSpawnLoc != FVector::ZeroVector)
			{
				FVector tmpTargetLoc = tmpCharacter->GetTarget()->GetActorLocation();

				tmpDir = (tmpTargetLoc - tmpSpawnLoc).GetSafeNormal();
			}
			else
			{
				//if (GEngine != nullptr) GEngine->AddOnScreenDebugMessage(-1, 3, FColor::Red, TEXT("AN_Monster_SpiralPattern::Notify: tmpTarget is nullptr"));
				return;
			}

			float tmpDamage = tmpCharacter->GetDamage();

			tmpBulletSpawner->MonsterAttack_NormalEnemy_SpiralPattern
			(
				BulletClass,
				BulletNums,
				BulletSpeed,
				IsBulletTrailOn,
				BulletTrailLifeTime,
				BulletTrailWidth,
				DamageMultiply,
				LifeTime,
				RollDegree,
				LocationOffSet,
				BulletScale,
				IsTargetingToTarget,
				StartRadius,
				EndRadius,
				AngleMultiply,
				LineSpace,
				CanDodge
			);
		}
		else
		{
			//if (GEngine != nullptr) GEngine->AddOnScreenDebugMessage(-1, 3, FColor::Red, TEXT("AN_Monster_SpiralPattern::Notify: tmpBulletSpawner is nullptr"));
			return;
		}
	}
	else
	{
		//if (GEngine != nullptr) GEngine->AddOnScreenDebugMessage(-1, 3, FColor::Red, TEXT("AN_Monster_SpiralPattern::Notify: Character is nullptr"));
		return;
	}
}
