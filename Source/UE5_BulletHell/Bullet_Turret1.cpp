#include "Bullet_Turret1.h"
#include "EffectManagerSubsystem.h"



ABullet_Turret1::ABullet_Turret1()
{
	CollisionComponent->InitSphereRadius(20.0f);
	CollisionComponent->SetCollisionProfileName(TEXT("EnemyAttack"));


	BulletName = FName("Bullet_Turret1");
}

void ABullet_Turret1::BeginPlay()
{
	Super::BeginPlay();
}

void ABullet_Turret1::PostInitializeComponents()
{
	Super::PostInitializeComponents();
}

void ABullet_Turret1::NotifyHit(UPrimitiveComponent* MyComp, AActor* Other, UPrimitiveComponent* OtherComp, bool bSelfMoved, FVector HitLocation, FVector HitNormal, FVector NormalImpulse, const FHitResult& Hit)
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

	//if(GEngine != nullptr) GEngine->AddOnScreenDebugMessage(-1, 1, FColor::Red, TEXT("Bullet_Turret1::NotifyHit: ") + Other->GetName());
}
