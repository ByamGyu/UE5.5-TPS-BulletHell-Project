#include "Bullet_Enemy_Homing.h"
#include "EffectManagerSubsystem.h"



ABullet_Enemy_Homing::ABullet_Enemy_Homing()
{
	CollisionComponent->InitSphereRadius(20.0f);
	CollisionComponent->SetCollisionProfileName(TEXT("EnemyAttack"));


	BulletName = FName("Bullet_Enemy_Homing");
}

void ABullet_Enemy_Homing::BeginPlay()
{
	Super::BeginPlay();
}

void ABullet_Enemy_Homing::PostInitializeComponents()
{
	Super::PostInitializeComponents();
}

void ABullet_Enemy_Homing::NotifyHit(UPrimitiveComponent* MyComp, AActor* Other, UPrimitiveComponent* OtherComp, bool bSelfMoved, FVector HitLocation, FVector HitNormal, FVector NormalImpulse, const FHitResult& Hit)
{
	if (EffectManagerSubsystem != nullptr)
	{
		FVector CurDir = GetVelocity().GetSafeNormal();
		FVector ReflectDir = CurDir.MirrorByVector(HitNormal);

		// 튕기는 방향에 약간 랜덤성 추가
		FVector SplashDir = ReflectDir + FMath::VRand() * 0.2f;
		FVector tmpScale = FVector(2.0f, 2.0f, 2.0f);

		EffectManagerSubsystem->SpawnEffectAtLocation(
			"Enemy_Turret1_Bullet_Impact",
			HitLocation,
			SplashDir.Rotation(),
			tmpScale
		);
	}

	Super::NotifyHit(MyComp, Other, OtherComp, bSelfMoved, HitLocation, HitNormal, NormalImpulse, Hit);
}
