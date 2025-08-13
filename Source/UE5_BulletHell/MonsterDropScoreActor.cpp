#include "MonsterDropScoreActor.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "Engine/GameInstance.h"
#include "PlayerCharacter.h"

#include "NiagaraComponent.h"
#include "NiagaraFunctionLibrary.h"

#include "SoundManagerSubsystem.h"
#include "EffectManagerSubsystem.h"



AMonsterDropScoreActor::AMonsterDropScoreActor()
{
	PrimaryActorTick.bCanEverTick = false;


	CollisionComponent1 = CreateDefaultSubobject<USphereComponent>(TEXT("CollisionComponent1"));
	CollisionComponent1->InitSphereRadius(10.0f);
	RootComponent = CollisionComponent1;

	CollisionComponent2 = CreateDefaultSubobject<USphereComponent>(TEXT("CollisionComponent2"));
	CollisionComponent2->InitSphereRadius(350.0f);
	CollisionComponent2->SetupAttachment(GetRootComponent());

	CollisionComponent1->SetGenerateOverlapEvents(true);
	CollisionComponent1->SetNotifyRigidBodyCollision(false);
	CollisionComponent2->SetGenerateOverlapEvents(true);
	CollisionComponent2->SetNotifyRigidBodyCollision(false);

	// 이펙트 설정은 BP에서 해줬음
	PSComponent_Body = CreateDefaultSubobject<UParticleSystemComponent>(TEXT("PSComponent_Body"));
	PSComponent_Body->SetupAttachment(GetRootComponent());

	// 프로젝타일 무브먼트 컴포넌트 설정하기
	ProjectileMovementComponent = CreateDefaultSubobject<UProjectileMovementComponent>(TEXT("ProjectileMovementComponent"));
	ProjectileMovementComponent->InitialSpeed = 0.0f;
	ProjectileMovementComponent->MaxSpeed = 1000.0f;
	ProjectileMovementComponent->bRotationFollowsVelocity = true;
	ProjectileMovementComponent->bShouldBounce = false;
	ProjectileMovementComponent->ProjectileGravityScale = 0.0f;
	ProjectileMovementComponent->Bounciness = 0.0f;

	// 디폴트 수명 60초
	ActiveTime = 60;
}

void AMonsterDropScoreActor::BeginPlay()
{
	Super::BeginPlay();	


	CollisionComponent1->OnComponentBeginOverlap.AddDynamic(this, &AMonsterDropScoreActor::OnCollisionComponent1BeginOverlap);
	CollisionComponent2->OnComponentBeginOverlap.AddDynamic(this, &AMonsterDropScoreActor::OnCollisionComponent2BeginOverlap);

	SoundManagerSubsystem = GetGameInstance()->GetSubsystem<USoundManagerSubsystem>();
	EffectManagerSubsystem = GetGameInstance()->GetSubsystem<UEffectManagerSubsystem>();
}

void AMonsterDropScoreActor::SetHomingValue(AActor* _TargetActor, float _Speed, float _HomingPower)
{
	if (IsValid(_TargetActor) == false)
	{
		TargetActor = nullptr;
		ProjectileMovementComponent->HomingTargetComponent = nullptr;
		ProjectileMovementComponent->bIsHomingProjectile = false;
		ProjectileMovementComponent->HomingAccelerationMagnitude = 0.0f;
	}
	else
	{
		UPrimitiveComponent* tmpComp = Cast<UPrimitiveComponent>(_TargetActor->GetRootComponent());

		TargetActor = _TargetActor;
		ProjectileMovementComponent->HomingTargetComponent = tmpComp;
		ProjectileMovementComponent->bIsHomingProjectile = true;
		ProjectileMovementComponent->HomingAccelerationMagnitude = _HomingPower;
		ProjectileMovementComponent->ProjectileGravityScale = 0.0f;
	}
}

void AMonsterDropScoreActor::TimerHandleFunc_RunDeActiveTimer()
{
	GetWorldTimerManager().SetTimer
	(
		TimerHandle_DeActive,
		this,
		&AMonsterDropScoreActor::DeActive,
		ActiveTime,
		false
	);
}

void AMonsterDropScoreActor::DeActive()
{
	GetWorldTimerManager().ClearTimer(TimerHandle_DeActive);

	SetActive(false, FName(""), FName(""));
}

void AMonsterDropScoreActor::SetActive(bool _IsActive, FName _Collision1Name, FName _Collision2Name)
{
	if (_IsActive == true)
	{
		// 이거 꼭 가장 먼저 해야함! 캐스케이드 시스템 안보이는 문제 있음!!!!
		this->SetActorHiddenInGame(false);

		if (CollisionComponent1 != nullptr)
		{
			CollisionComponent1->SetActive(true, true);
			CollisionComponent1->SetCollisionProfileName(_Collision1Name);
			CollisionComponent1->SetHiddenInGame(true);
		}
		if (CollisionComponent2 != nullptr)
		{
			CollisionComponent2->SetActive(true, true);
			CollisionComponent2->SetCollisionProfileName(_Collision2Name);
			CollisionComponent2->SetHiddenInGame(true);
		}
		if (PSComponent_Body != nullptr)
		{
			PSComponent_Body->SetActive(true, true);
		}
		if (ProjectileMovementComponent != nullptr)
		{
			ProjectileMovementComponent->SetActive(true, true);
		}

		// 수명 설정
		TimerHandleFunc_RunDeActiveTimer();

		IsActive = true;
	}
	else if(_IsActive == false)
	{
		// 이거 꼭 가장 먼저 해야함! 캐스케이드 시스템 안보이는 문제 있음!!!!
		this->SetActorHiddenInGame(true);

		if (CollisionComponent1 != nullptr)
		{
			CollisionComponent1->SetActive(false, true);
			CollisionComponent1->SetCollisionProfileName(TEXT("NoCollision"));
			CollisionComponent1->SetHiddenInGame(true);
		}
		if (CollisionComponent2 != nullptr)
		{
			CollisionComponent2->SetActive(false, true);
			CollisionComponent2->SetCollisionProfileName(TEXT("NoCollision"));
			CollisionComponent2->SetHiddenInGame(true);
		}
		if (PSComponent_Body != nullptr)
		{
			PSComponent_Body->SetActive(false, true);
		}
		if (ProjectileMovementComponent != nullptr)
		{
			ProjectileMovementComponent->SetActive(true, true);
			ProjectileMovementComponent->StopMovementImmediately();
		}

		Score = 0;
		IsDetectPlayer = false;

		ProjectileMovementComponent->ProjectileGravityScale = 0.0f;
		ProjectileMovementComponent->Velocity = FVector::ZeroVector;

		SetActorScale3D(FVector(1.0f, 1.0f, 1.0f));

		// 타이머 핸들 모두 꺼주기
		GetWorld()->GetTimerManager().ClearTimer(TimerHandle_DeActive);

		// 아주 가끔 위치 변경할 때 이펙트가 따라가면서 쭉 늘어나는 문제 때문에 위치 변경은 마지막에 수행함
		SetActorLocation(FVector(0, 0, 0));
		SetActorRotation(FRotator::ZeroRotator);

		IsActive = false;
	}
}

void AMonsterDropScoreActor::SetActiveTime(int _Value)
{
	if (_Value < 0) _Value = 0;

	ActiveTime = _Value;
}

void AMonsterDropScoreActor::OnCollisionComponent1BeginOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	//GEngine->AddOnScreenDebugMessage(-1, 1, FColor::Red, TEXT("MonsterDropScoreActor::OnCollisionComponent1BeginOverlap"));

	APlayerCharacter* tmpPlayer = Cast<APlayerCharacter>(OtherActor);
	if (IsValid(tmpPlayer) == true)
	{
		FVector OtherActorLocation = OtherActor->GetActorLocation();
		FVector Owner3DScale = GetActorScale3D();

		// 아이템 사라질 때 이펙트 스폰
		if (EffectManagerSubsystem != nullptr)
		{
			EffectManagerSubsystem->SpawnEffectAtLocation
			(
				"ScoreActor_Disappear",
				OtherActorLocation,
				FRotator::ZeroRotator,
				Owner3DScale
			);
		}

		// 플레이어 캐릭터에게 점수 얻는 이펙트 스폰
		if (EffectManagerSubsystem != nullptr)
		{
			EffectManagerSubsystem->SpawnEffectAtLocation
			(
				"PlayerCharacter_AddScore",
				OtherActorLocation,
				FRotator::ZeroRotator,
				Owner3DScale
			);
		}

		// 플레이어 캐릭터 점수 얻을 때 효과음
		if (SoundManagerSubsystem != nullptr)
		{
			SoundManagerSubsystem->PlaySEAtLocation
			(
				"SE_PlayerCharacter_AddScore",
				OtherActorLocation
			);
		}

		// 플레이어에게 점수 추가
		tmpPlayer->AddScore(Score);


		SetActive(false, FName("NoCollision"), FName("NoCollision"));
	}
}

void AMonsterDropScoreActor::OnCollisionComponent2BeginOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	APlayerCharacter* tmpPlayer = Cast<APlayerCharacter>(OtherActor);
	// 한 번만 동작하게, 처음 만난 캐릭터 하나만 쫓아가게
	if (IsValid(tmpPlayer) == true && IsDetectPlayer == false)
	{
		IsDetectPlayer = true;
		ProjectileMovementComponent->ProjectileGravityScale = 0.0f;

		SetHomingValue(tmpPlayer, 1000.0f, 5000.0f);
	}
}
