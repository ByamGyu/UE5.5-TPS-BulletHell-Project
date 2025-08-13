#include "Bullet_Enemy_Range1.h"
#include "EffectManagerSubsystem.h"



ABullet_Enemy_Range1::ABullet_Enemy_Range1()
{
	CollisionComponent->InitSphereRadius(20.0f);
	CollisionComponent->SetCollisionProfileName(TEXT("EnemyAttack"));


	BulletName = FName("Bullet_Enemy_Range1");
}

void ABullet_Enemy_Range1::BeginPlay()
{
	Super::BeginPlay();
}

void ABullet_Enemy_Range1::PostInitializeComponents()
{
	Super::PostInitializeComponents();
}

void ABullet_Enemy_Range1::NotifyHit(UPrimitiveComponent* MyComp, AActor* Other, UPrimitiveComponent* OtherComp, bool bSelfMoved, FVector HitLocation, FVector HitNormal, FVector NormalImpulse, const FHitResult& Hit)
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

	Super::NotifyHit(MyComp, Other, OtherComp, bSelfMoved, HitLocation, HitNormal, NormalImpulse, Hit);
}
