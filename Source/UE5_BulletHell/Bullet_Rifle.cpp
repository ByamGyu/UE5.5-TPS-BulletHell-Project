#include "Bullet_Rifle.h"
#include "EffectManagerSubsystem.h"



ABullet_Rifle::ABullet_Rifle()
{
	CollisionComponent->SetCollisionProfileName(TEXT("PlayerAttack"));
	CollisionComponent->InitSphereRadius(10.0f);


	BulletName = FName("Bullet_Rifle");
}

void ABullet_Rifle::BeginPlay()
{
	Super::BeginPlay();
}

void ABullet_Rifle::PostInitializeComponents()
{
	Super::PostInitializeComponents();
}

void ABullet_Rifle::NotifyHit(UPrimitiveComponent* MyComp, AActor* Other, UPrimitiveComponent* OtherComp, bool bSelfMoved, FVector HitLocation, FVector HitNormal, FVector NormalImpulse, const FHitResult& Hit)
{
	if (EffectManagerSubsystem != nullptr)
	{
		FVector CurDir = GetVelocity().GetSafeNormal();
		FVector ReflectDir = CurDir.MirrorByVector(HitNormal);

		// 튕기는 방향에 약간 랜덤성 추가
		FVector SplashDir = ReflectDir + FMath::VRand() * 0.2f;


		EffectManagerSubsystem->SpawnEffectAtLocation(
			"PlayerCharacter_Rifle_Bullet_Hit_World",
			HitLocation,
			SplashDir.Rotation()
		);
	}

	Super::NotifyHit(MyComp, Other, OtherComp, bSelfMoved, HitLocation, HitNormal, NormalImpulse, Hit);

	//if(GEngine != nullptr) GEngine->AddOnScreenDebugMessage(-1, 1, FColor::Red, TEXT("Bullet_Rifle::NotifyHit: ") + Other->GetName());
}
