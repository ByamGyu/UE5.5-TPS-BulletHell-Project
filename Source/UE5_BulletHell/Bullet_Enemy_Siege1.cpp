#include "Bullet_Enemy_Siege1.h"
#include "EffectManagerSubsystem.h"

#include "ObjectPoolSubsystem.h"
#include "Engine/GameInstance.h"
#include "Bullet_Enemy_AOERing.h"



ABullet_Enemy_Siege1::ABullet_Enemy_Siege1()
{
	CollisionComponent->InitSphereRadius(20.0f);
	CollisionComponent->SetCollisionProfileName(TEXT("EnemyAttack"));


	BulletName = FName("Bullet_Enemy_Siege1");
}

void ABullet_Enemy_Siege1::BeginPlay()
{
	Super::BeginPlay();


	ObjectPoolSubsystem = GetWorld()->GetSubsystem<UObjectPoolSubsystem>();
}

void ABullet_Enemy_Siege1::PostInitializeComponents()
{
	Super::PostInitializeComponents();
}

void ABullet_Enemy_Siege1::NotifyHit(UPrimitiveComponent* MyComp, AActor* Other, UPrimitiveComponent* OtherComp, bool bSelfMoved, FVector HitLocation, FVector HitNormal, FVector NormalImpulse, const FHitResult& Hit)
{
	if (EffectManagerSubsystem != nullptr)
	{
		FVector CurDir = GetVelocity().GetSafeNormal();
		FVector tmpScale = FVector(1.0f, 1.0f, 1.0f);

		// 착탄 이펙트
		EffectManagerSubsystem->SpawnEffectAtLocation(
			"Enemy_Range1_Bullet_Impact",
			HitLocation,
			FRotator::ZeroRotator,
			tmpScale
		);

		// 착탄 연기 이펙트
		EffectManagerSubsystem->SpawnEffectAtLocation(
			"Enemy_Range1_Bullet_Impact_Smoke",
			HitLocation,
			FRotator::ZeroRotator,
			tmpScale
		);
	}

	if (ObjectPoolSubsystem != nullptr)
	{
		ABullet_Enemy_AOERing* tmpBullet = ObjectPoolSubsystem->GetBulletEnemyAOERing();
		if (tmpBullet != nullptr)
		{
			tmpBullet->SetActorLocation(HitLocation);

			tmpBullet->SetActive(true, FName("EnemyAOEAttack"));
			tmpBullet->SetLifeTime(3.0f);
			tmpBullet->SetDamage(this->GetDamage() * 0.5f);
			tmpBullet->SetChangeScale3DRatio(FVector(0.013f, 0.013f, 0.0065f));
			tmpBullet->TimerHandleFunc_RunChangeScale3D();
		}
	}


	Super::NotifyHit(MyComp, Other, OtherComp, bSelfMoved, HitLocation, HitNormal, NormalImpulse, Hit);
}
