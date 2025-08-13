#include "AN_Monster_FireBullets_HighAngle.h"
#include "Animation/AnimInstance.h"
#include "Animation/AnimMontage.h"
#include "Components/SkeletalMeshComponent.h"
#include "AC_BulletSpawner.h"

#include "AllMonsterBase.h"



UAN_Monster_FireBullets_HighAngle::UAN_Monster_FireBullets_HighAngle()
{
}

void UAN_Monster_FireBullets_HighAngle::Notify(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation)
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
				if (GEngine != nullptr) GEngine->AddOnScreenDebugMessage(-1, 3, FColor::Red, TEXT("AN_Monster_FireBullets_HighAngle::Notify: Socket is Not Exist"));
				return;
			}

			if (IsValid(tmpCharacter->GetTarget()) == false)
			{
				if (GEngine != nullptr) GEngine->AddOnScreenDebugMessage(-1, 3, FColor::Red, TEXT("AN_Monster_FireBullets_HighAngle::Notify: TargetActor is Not Exist"));
				return;
			}


			float tmpDamage = tmpCharacter->GetDamage();

			FVector tmpSpawnLoc = MeshComp->GetSocketLocation(FireSocketName);
			FVector tmpDestLoc = tmpCharacter->GetTarget()->GetActorLocation();			

			tmpBulletSpawner->FireArcAnyBulletClass(
				BulletClass,
				tmpSpawnLoc,
				tmpDestLoc,
				ArcParam,
				tmpDamage * DamageMultiply,
				LifeTime,
				CollisionName,
				DrawDebugLine
			);
		}
		else
		{
			if (GEngine != nullptr) GEngine->AddOnScreenDebugMessage(-1, 3, FColor::Red, TEXT("AN_Monster_FireBullets_HighAngle::Notify: tmpBulletSpawner is nullptr"));
			return;
		}
	}
	else
	{
		if (GEngine != nullptr) GEngine->AddOnScreenDebugMessage(-1, 3, FColor::Red, TEXT("AN_Monster_FireBullets_HighAngle::Notify: Character is nullptr"));
		return;
	}
}
