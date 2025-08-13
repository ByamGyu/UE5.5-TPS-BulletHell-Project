#include "Bullet_Test.h"
#include "NiagaraFunctionLibrary.h"
#include "NiagaraComponent.h"
#include "EffectManagerSubsystem.h"
#include "SoundManagerSubsystem.h"



ABullet_Test::ABullet_Test()
{
	CollisionComponent->SetCollisionProfileName(TEXT("PlayerAttack"));
	CollisionComponent->InitSphereRadius(10.0f); // 콜리전 테스트 중


	BulletName = FName("Bullet_Test");
}

void ABullet_Test::BeginPlay()
{
	Super::BeginPlay();
}

void ABullet_Test::PostInitializeComponents()
{
	Super::PostInitializeComponents();
}

void ABullet_Test::NotifyHit(UPrimitiveComponent* MyComp, AActor* Other, UPrimitiveComponent* OtherComp, bool bSelfMoved, FVector HitLocation, FVector HitNormal, FVector NormalImpulse, const FHitResult& Hit)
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


	//GEngine->AddOnScreenDebugMessage(-1, 1, FColor::Red, TEXT("Bullet_Test::NotifyHit: ") + Other->GetName());
}
