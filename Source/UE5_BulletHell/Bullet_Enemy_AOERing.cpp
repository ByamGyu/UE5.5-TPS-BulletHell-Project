#include "Bullet_Enemy_AOERing.h"
#include "EffectManagerSubsystem.h"
#include "SoundManagerSubsystem.h"
#include "Engine/GameInstance.h"
#include "Playercharacter.h"



ABullet_Enemy_AOERing::ABullet_Enemy_AOERing()
{
	CollisionComponent->InitSphereRadius(0.0f);
	CollisionComponent->SetCollisionProfileName(TEXT("NoCollision"));


	Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMesh"));
	Mesh->SetWorldRotation(FRotator(0.0f, 0.0f, 0.0f));
	Mesh->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	Mesh->SetCollisionProfileName(TEXT("EnemyAttack"));
	Mesh->SetupAttachment(GetRootComponent());

	BulletName = FName("Bullet_Enemy_AOERing");

	SetActorScale3D(FVector(0.1, 0.1f, 0.5f));
}

void ABullet_Enemy_AOERing::BeginPlay()
{
	SoundManagerSubsystem = GetGameInstance()->GetSubsystem<USoundManagerSubsystem>();
	EffectManagerSubsystem = GetGameInstance()->GetSubsystem<UEffectManagerSubsystem>();
}

void ABullet_Enemy_AOERing::PostInitializeComponents()
{
	Super::PostInitializeComponents();
}

void ABullet_Enemy_AOERing::NotifyHit(UPrimitiveComponent* MyComp, AActor* Other, UPrimitiveComponent* OtherComp, bool bSelfMoved, FVector HitLocation, FVector HitNormal, FVector NormalImpulse, const FHitResult& Hit)
{
	// 아무것도 안함
}

void ABullet_Enemy_AOERing::NotifyActorBeginOverlap(AActor* OtherActor)
{
	Super::NotifyActorBeginOverlap(OtherActor);


	APlayerCharacter* tmpPlayer = Cast<APlayerCharacter>(OtherActor);
	if (tmpPlayer != nullptr)
	{
		if (arr_OverlappedActors.Contains(tmpPlayer) == false)
		{
			FVector tmpUpVec = tmpPlayer->GetActorUpVector();
			FVector tmpRightVec = tmpPlayer->GetActorRightVector();

			arr_OverlappedActors.Add(tmpPlayer);
			tmpPlayer->CalculateCurHPWithDamage(-Damage, tmpPlayer->GetActorLocation(), tmpUpVec, tmpRightVec);
		}
	}
}

void ABullet_Enemy_AOERing::SetActive(bool _IsActive, FName _CollisionName)
{
	Super::SetActive(_IsActive, _CollisionName);


	if (_IsActive == true)
	{
		arr_OverlappedActors.Empty();

		if (Mesh != nullptr)
		{
			Mesh->SetCollisionProfileName(_CollisionName);
			Mesh->SetVisibility(true);
		}
	}
	else if(_IsActive == false)
	{
		GetWorld()->GetTimerManager().ClearTimer(TimerHandle_ChangeScale3D);

		SetActorScale3D(FVector(0.1, 0.1f, 0.25f));

		arr_OverlappedActors.Empty();

		if (Mesh != nullptr)
		{
			Mesh->SetCollisionProfileName("NoCollision");
		}
	}
}

void ABullet_Enemy_AOERing::SetChangeScale3DRatio(FVector _ChangeScale3DValue)
{
	float tmpx = _ChangeScale3DValue.X;
	float tmpy = _ChangeScale3DValue.Y;
	float tmpz = _ChangeScale3DValue.Z;

	if (tmpx < 0.0f) tmpx = 0.0f;
	if (tmpy < 0.0f) tmpy = 0.0f;
	if (tmpz < 0.0f) tmpz = 0.0f;

	ChangeScale3DRatio = FVector(tmpx, tmpy, tmpz);
}

void ABullet_Enemy_AOERing::TimerHandleFunc_RunChangeScale3D()
{
	if (GetWorld() != nullptr)
	{
		GetWorld()->GetTimerManager().SetTimer(
			TimerHandle_ChangeScale3D,
			this,
			&ABullet_Enemy_AOERing::ChangeScale3D,
			0.013f,
			true
		);
	}
}

void ABullet_Enemy_AOERing::ChangeScale3D()
{
	FVector CurScale = GetActorScale3D();
	CurScale += ChangeScale3DRatio;

	SetActorScale3D(CurScale);
}
