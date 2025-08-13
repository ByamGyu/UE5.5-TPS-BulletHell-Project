#include "AN_Monster_SpawnAOERing.h"
#include "Bullet_Enemy_AOERing.h"
#include "Animation/AnimInstance.h"
#include "Animation/AnimMontage.h"
#include "Components/SkeletalMeshComponent.h"
#include "AC_BulletSpawner.h"

#include "AllMonsterBase.h"



UAN_Monster_SpawnAOERing::UAN_Monster_SpawnAOERing()
{

}

void UAN_Monster_SpawnAOERing::Notify(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation)
{
	if (MeshComp == nullptr) return;


	AAllMonsterBase* tmpCharacter = Cast<AAllMonsterBase>(MeshComp->GetOwner());
	if (tmpCharacter != nullptr)
	{
		UAC_BulletSpawner* tmpBulletSpawner = tmpCharacter->GetBulletSpawner();
		if (tmpBulletSpawner == nullptr)
		{
			if (GEngine != nullptr) GEngine->AddOnScreenDebugMessage(-1, 3, FColor::Red, TEXT("AN_Monster_SpawnAOERing::Notify: tmpBulletSpawner is nullptr"));
			return;
		}

		FVector tmpSpawnLoc = MeshComp->GetSocketLocation(FireSocketName);
		if (tmpCharacter->GetTarget() != nullptr && tmpSpawnLoc != FVector::ZeroVector)
		{
			FVector tmpTargetLoc = tmpCharacter->GetTarget()->GetActorLocation();
		}

		float tmpDamage = tmpCharacter->GetDamage();

		tmpBulletSpawner->SpawnAOEBullet(
			tmpSpawnLoc,
			LifeTime,
			tmpDamage * DamageMultiply,
			ChangeScale3DRatio
		);
	}
	else
	{
		if (GEngine != nullptr) GEngine->AddOnScreenDebugMessage(-1, 3, FColor::Red, TEXT("AN_Monster_SpawnAOERing::Notify: Character is nullptr"));
		return;
	}
}
