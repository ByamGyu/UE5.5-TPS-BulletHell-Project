#include "Bullet_Shotgun.h"
#include "EffectManagerSubsystem.h"



ABullet_Shotgun::ABullet_Shotgun()
{
	CollisionComponent->SetCollisionProfileName(TEXT("PlayerAttack"));
	CollisionComponent->InitSphereRadius(10.0f);


	BulletName = FName("Bullet_Shotgun");
}

void ABullet_Shotgun::BeginPlay()
{
	Super::BeginPlay();
}

void ABullet_Shotgun::PostInitializeComponents()
{
	Super::PostInitializeComponents();
}

void ABullet_Shotgun::NotifyHit(UPrimitiveComponent* MyComp, AActor* Other, UPrimitiveComponent* OtherComp, bool bSelfMoved, FVector HitLocation, FVector HitNormal, FVector NormalImpulse, const FHitResult& Hit)
{
	if (EffectManagerSubsystem != nullptr)
	{
		FVector CurDir = GetVelocity().GetSafeNormal();
		FVector ReflectDir = CurDir.MirrorByVector(HitNormal);

		// 튕기는 방향에 약간 랜덤성 추가
		FVector SplashDir = ReflectDir + FMath::VRand() * 0.2f;


		EffectManagerSubsystem->SpawnEffectAtLocation(
			"PlayerCharacter_Shotgun_Bullet_Hit_World",
			HitLocation,
			SplashDir.Rotation()
		);
	}

	Super::NotifyHit(MyComp, Other, OtherComp, bSelfMoved, HitLocation, HitNormal, NormalImpulse, Hit);
}
