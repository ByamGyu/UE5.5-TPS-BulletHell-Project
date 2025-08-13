#include "Turret1AnimInstance.h"

#include "Enemy_Turret1.h"



UTurret1AnimInstance::UTurret1AnimInstance()
	:
	OpenPanel(false),
	Aiming(false),
	OpenShield(false),
	IsHit(false),
	IsFiring(false),
	DistanceToTarget(0.0f),
	TurretDamage(0.0f),
	Tower_Variation(0),
	HitVariation(0)
{

}

void UTurret1AnimInstance::NativeInitializeAnimation()
{
	Super::NativeInitializeAnimation();

	
	AEnemy_Turret1* tmpOwner = Cast<AEnemy_Turret1>(TryGetPawnOwner());
	if (tmpOwner != nullptr) Owner = tmpOwner;
}

void UTurret1AnimInstance::NativeUpdateAnimation(float DeltaSeconds)
{
	Super::NativeUpdateAnimation(DeltaSeconds);


	if(Owner != nullptr)
	{
		Target = Owner->GetTarget();
		if (Target != nullptr) // 타겟이 있으면
		{
			IsTargetExist = true;
			TargetLocation = Cast<AEnemy_Turret1>(Owner)->GetTargetActorLerpLocation();
			DistanceToTarget = Cast<AEnemy_Turret1>(Owner)->GetDistanceToTargetActor();
		}
		else // 타겟이 없으면
		{
			IsTargetExist = false;
			FVector tmpLoc1 = Owner->GetActorLocation();
			FVector tmpLoc2 = Owner->GetActorLocation() + Owner->GetActorForwardVector() * 100.0f;

			TargetLocation = tmpLoc1 + tmpLoc2;
		}
	}
}

void UTurret1AnimInstance::AnimNotify_InitFire()
{

}

void UTurret1AnimInstance::AnimNotify_Fire()
{

}

void UTurret1AnimInstance::AnimNotify_FireHoming()
{

}

void UTurret1AnimInstance::AnimNotify_SetActiveFalse()
{

}
