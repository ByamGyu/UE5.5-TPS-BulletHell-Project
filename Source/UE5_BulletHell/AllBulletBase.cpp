#include "AllBulletBase.h"
#include "GameFramework/ProjectileMovementComponent.h"

#include "NiagaraComponent.h"
#include "NiagaraFunctionLibrary.h"

#include "Engine/GameInstance.h"

#include "SoundManagerSubsystem.h"
#include "EffectManagerSubsystem.h"

#include "AllCharacterBase.h"
#include "Enemy_Boss_Final.h"



AAllBulletBase::AAllBulletBase()
{
	PrimaryActorTick.bCanEverTick = false;

	// 콜리전 및 루트컴포넌트 설정
	CollisionComponent = CreateDefaultSubobject<USphereComponent>(TEXT("CollisionComponent"));
	CollisionComponent->InitSphereRadius(10.0f);
	// !!!!! 콜리전 설정해야함, (자식에서 하고, 필요하면 여기서) !!!!!
	RootComponent = CollisionComponent;

	CollisionComponent->SetGenerateOverlapEvents(false);
	CollisionComponent->SetNotifyRigidBodyCollision(true);

	// Mesh (있으면) Mesh는 콜리전 없게 설정
	// 필요하면 자식 클래스에서 생성하기

	NSComponent_Trail = CreateDefaultSubobject<UNiagaraComponent>(TEXT("NSComponent_Trail"));
	NSComponent_Trail->SetupAttachment(GetRootComponent());

	PSComponent_Body = CreateDefaultSubobject<UParticleSystemComponent>(TEXT("PSComponent_Body"));
	PSComponent_Body->SetupAttachment(GetRootComponent());

	// 프로젝타일 무브먼트 컴포넌트 설정하기
	ProjectileMovementComponent = CreateDefaultSubobject<UProjectileMovementComponent>(TEXT("ProjectileMovementComponent"));
	ProjectileMovementComponent->InitialSpeed = 0.0f;
	ProjectileMovementComponent->MaxSpeed = 0.0f;
	ProjectileMovementComponent->bRotationFollowsVelocity = true;
	ProjectileMovementComponent->bShouldBounce = false;
	ProjectileMovementComponent->ProjectileGravityScale = 0.0f;
	ProjectileMovementComponent->Bounciness = 0.0f;

	
	static ConstructorHelpers::FObjectFinder<UDataTable> DT_BulletData(TEXT("/Game/MyFolder/DataTables/DT_BulletInfo"));
	if (DT_BulletData.Succeeded()) DT_BulletInfo = DT_BulletData.Object;
}

void AAllBulletBase::BeginPlay()
{
	Super::BeginPlay();
	

	SoundManagerSubsystem = GetGameInstance()->GetSubsystem<USoundManagerSubsystem>();
	EffectManagerSubsystem = GetGameInstance()->GetSubsystem<UEffectManagerSubsystem>();

	if (DT_BulletInfo != nullptr)
	{
		FSTR_BulletInfo* tmpBulletInfo;
		tmpBulletInfo = DT_BulletInfo->FindRow<FSTR_BulletInfo>(BulletName, FString(""));

		if (tmpBulletInfo->Bullet_SM != nullptr)
		{
			Mesh->SetStaticMesh(tmpBulletInfo->Bullet_SM);

			if (tmpBulletInfo->Bullet_Material != nullptr)
			{
				Mesh->SetMaterial(0, tmpBulletInfo->Bullet_Material);
			}

			if (tmpBulletInfo->Bullet_BodyColor != FLinearColor(-1.0f, -1.0f, -1.0f, -1.0f))
			{
				if (Mesh != nullptr)
				{
					ChangeMeshColor(tmpBulletInfo->Bullet_BodyColor);
				}
			}
		}
		else // Mesh가 없으면 파티클 시스템으로 몸통 표현
		{
			if (tmpBulletInfo->PS_BulletBody != nullptr)
			{
				PS_BulletBody = tmpBulletInfo->PS_BulletBody;
				PSComponent_Body->SetTemplate(PS_BulletBody);
			}
		}
		
		if (tmpBulletInfo->NS_BulletTrail != nullptr)
		{
			NS_BulletTrail = tmpBulletInfo->NS_BulletTrail;
			NSComponent_Trail->SetAsset(NS_BulletTrail);

			if (tmpBulletInfo->Bullet_TrailColor != FLinearColor(-1.0f, -1.0f, -1.0f, -1.0f))
			{
				if (NSComponent_Trail != nullptr)
				{
					FColor tmpColor = tmpBulletInfo->Bullet_TrailColor.ToFColor(true);
					FVector tmpVec = FVector(tmpColor.R, tmpColor.G, tmpColor.B);
					NSComponent_Trail->SetVariableVec3(FName("U_Color"), tmpVec);
				}
			}

			if (tmpBulletInfo->Trail_LifeTime != -1.0f)
			{
				if (NSComponent_Trail != nullptr)
				{
					NSComponent_Trail->SetVariableFloat(FName("U_LifeTime"), tmpBulletInfo->Trail_LifeTime);
				}
			}

			if (tmpBulletInfo->Trail_RibbonWidth != -1.0f)
			{
				if (NSComponent_Trail != nullptr)
				{
					NSComponent_Trail->SetVariableFloat(FName("U_RibbonWidth"), tmpBulletInfo->Trail_RibbonWidth);
				}
			}
		}

		if (tmpBulletInfo->CollisionRadius != -1.0f)
		{
			CollisionComponent->InitSphereRadius(tmpBulletInfo->CollisionRadius);
		}

		if (tmpBulletInfo->CollisionName != FName(""))
		{			
			CollisionName = tmpBulletInfo->CollisionName;
			CollisionComponent->SetCollisionProfileName(CollisionName);
		}

		if (tmpBulletInfo->Bullet_Speed != -1.0f)
		{
			SetSpeed(tmpBulletInfo->Bullet_Speed);
		}

		if (tmpBulletInfo->Bullet_LifeTime < 0.0f)
		{
			LifeTime = 0.0f;
		}
		else LifeTime = tmpBulletInfo->Bullet_LifeTime;

		if (tmpBulletInfo->Bullet_Damage)
		{
			DefaultDamage = tmpBulletInfo->Bullet_Damage;
			SetDamage(tmpBulletInfo->Bullet_Damage);
		}

		if (tmpBulletInfo->BulletDamageDecreaseInfo.IsUseBulletDamageDecreasePerDistance == true)
		{
			DamageDecreaseInfo.IsUseBulletDamageDecreasePerDistance = tmpBulletInfo->BulletDamageDecreaseInfo.IsUseBulletDamageDecreasePerDistance;
			DamageDecreaseInfo.DamageDecreaseRatioPer1Meter = tmpBulletInfo->BulletDamageDecreaseInfo.DamageDecreaseRatioPer1Meter;
			DamageDecreaseInfo.DecreaseMaxValue = tmpBulletInfo->BulletDamageDecreaseInfo.DecreaseMaxValue;
			DamageDecreaseInfo.DecreaseActiveMinLength = tmpBulletInfo->BulletDamageDecreaseInfo.DecreaseActiveMinLength;
		}

		CanDodge = tmpBulletInfo->CanDodge;
	}


	if (Mesh != nullptr)
	{
		Mesh->SetCollisionProfileName(TEXT("NoCollision"));
		Mesh->CastShadow = false;
	}

	SetActive(false, FName("NoCollision")); // 초기에는 비활성화
	SetLifeTime(0.0f);
}

void AAllBulletBase::PostInitializeComponents()
{
	Super::PostInitializeComponents();
}

void AAllBulletBase::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

UDataTable* AAllBulletBase::GetBulletDT()
{
	if (DT_BulletInfo != nullptr) return DT_BulletInfo;
	else return nullptr;
}

void AAllBulletBase::ChangeMeshColor(FLinearColor _Color)
{
	if (Mesh == nullptr) return;
	

	if (MeshMaterialInst != nullptr)
	{
		MeshMaterialInst->SetVectorParameterValue(FName("Color"), _Color);
	}
	else
	{
		UMaterialInterface* tmpMaterial = Mesh->GetMaterial(0);
		if (tmpMaterial == nullptr) return;

		UMaterialInstanceDynamic* tmpMaterialInstance = Mesh->CreateDynamicMaterialInstance(0, tmpMaterial);
		if (tmpMaterialInstance != nullptr)
		{
			tmpMaterialInstance->SetVectorParameterValue(FName("Color"), _Color);
			MeshMaterialInst = tmpMaterialInstance;
		}
	}
}

void AAllBulletBase::SetBulletTrailOnOff(bool _Value)
{
	if (NSComponent_Trail == nullptr || NS_BulletTrail == nullptr) return;


	if (_Value == true)
	{
		NSComponent_Trail->SetActive(true, true);
	}
	else if (_Value == false)
	{
		NSComponent_Trail->SetActive(false, true);
	}
}

void AAllBulletBase::SetBulletTrailColor(FLinearColor _Color)
{
	if (NSComponent_Trail == nullptr || NS_BulletTrail == nullptr) return;


	FVector tmpColor = FVector(_Color.R, _Color.G, _Color.B);
	NSComponent_Trail->SetNiagaraVariableVec3("U_Color", tmpColor);
}

void AAllBulletBase::SetBulletTrailLifeTime(float _Value)
{
	if (NSComponent_Trail == nullptr || NS_BulletTrail == nullptr) return;


	NSComponent_Trail->SetFloatParameter(FName("U_LifeTime"), _Value);
}

void AAllBulletBase::SetBulletTrailRibbonWidth(float _Value)
{
	if (NSComponent_Trail == nullptr || NS_BulletTrail == nullptr) return;


	NSComponent_Trail->SetFloatParameter(FName("U_RibbonWidth"), _Value);
}

UStaticMeshComponent* AAllBulletBase::GetMesh()
{
	if (Mesh != nullptr) return Mesh;

	return nullptr;
}

// 수명은 SetLifeTime()에서 설정할 것. SetActive(true)면 반드시 수명 설정할 것.
void AAllBulletBase::SetActive(bool _IsActive, FName _CollisionName)
{
	if (_IsActive == true)
	{
		//if(GEngine != nullptr) GEngine->AddOnScreenDebugMessage(-1, 2, FColor::Green, TEXT("AllBulletBase::SetActive True"));
		
		// 이거 꼭 가장 먼저 해야함! 캐스케이드 시스템 안보이는 문제 있음!!!!
		this->SetActorHiddenInGame(false);

		if (CollisionComponent != nullptr)
		{
			CollisionComponent->SetActive(true, true);
			CollisionComponent->SetCollisionProfileName(_CollisionName); // SetActorEnableCollision(false); 사용안한 이유는 구체적으로 콜리전 설정하는 경우가 있을까봐
			CollisionComponent->SetHiddenInGame(true);
		}
		if (NSComponent_Trail != nullptr)
		{
			NSComponent_Trail->SetActive(true, true);
		}
		if (PSComponent_Body != nullptr)
		{
			PSComponent_Body->SetActive(true, true);
		}
		if (Mesh != nullptr)
		{
			Mesh->SetActive(true, true);
		}
		if (ProjectileMovementComponent != nullptr)
		{
			ProjectileMovementComponent->SetActive(true, true);
		}

		// 발사된 위치(대미지 감소에 사용됨)
		if (DamageDecreaseInfo.IsUseBulletDamageDecreasePerDistance == true)
		{
			FiredLocation = GetActorLocation();
		}
		

		// 모든 설정이 변경된 후에 IsActive를 false로 변경함.
		IsActive = true; // 오브젝트 풀링에서 IsActive로 상태 판별하기 때문에 중요함!


		return;
	}
	else if (_IsActive == false)
	{
		//if (GEngine != nullptr) GEngine->AddOnScreenDebugMessage(-1, 2, FColor::Green, TEXT("AllBulletBase::SetActive False"));

		// 이거 꼭 가장 먼저 해야함! 캐스케이드 시스템 안보이는 문제 있음!!!!
		this->SetActorHiddenInGame(true);

		// 컴포넌트들 비활성화 시키기
		if (CollisionComponent != nullptr)
		{
			CollisionComponent->SetActive(false, true);
			CollisionComponent->SetCollisionProfileName(TEXT("NoCollision"));
		}
		if (NSComponent_Trail != nullptr)
		{
			NSComponent_Trail->SetActive(false, true);
		}
		if (PSComponent_Body != nullptr)
		{
			PSComponent_Body->SetActive(false, true);
		}
		if (Mesh != nullptr)
		{
			Mesh->SetActive(false, true);
		}
		if (ProjectileMovementComponent != nullptr)
		{
			ProjectileMovementComponent->SetActive(false, true);
			ProjectileMovementComponent->StopMovementImmediately();
		}

		// 대미지 원상복구
		Damage = DefaultDamage;

		ProjectileMovementComponent->ProjectileGravityScale = 0.0f;
		ProjectileMovementComponent->Velocity = FVector::ZeroVector;

		SetActorScale3D(FVector(1.0f, 1.0f, 1.0f));

		// 타이머 핸들 모두 꺼주기
		GetWorld()->GetTimerManager().ClearTimer(TimerHandle_LifeTime);
		GetWorld()->GetTimerManager().ClearTimer(LerpMove_TimerHandle);
		

		// 아주 가끔 위치 변경할 때 이펙트가 따라가면서 쭉 늘어나는 문제 때문에 위치 변경은 마지막에 수행함
		GetRootComponent()->SetWorldLocation(FVector(0, 0, 0));
		SetActorRotation(FRotator::ZeroRotator);

		// 거리에따른 대미지 감소 관련
		FiredLocation = FVector::ZeroVector;

		// 모든 설정이 변경된 후에 IsActive를 false로 변경함.
		IsActive = false; // 오브젝트 풀링에서 IsActive로 상태 판별하기 때문에 중요함!


		return;
	}
}

void AAllBulletBase::SetDefaultDamage(float _Value)
{
	if (_Value < 0.0f) _Value = 0.0f;

	DefaultDamage = _Value;
}

void AAllBulletBase::SetDamage(float _Value)
{
	if (_Value < 0.0f)
	{
		Damage = 0.0f;
		return;
	}

	Damage = _Value;
}

void AAllBulletBase::SetSpeed(float _Value)
{
	if (_Value < 0.0f)
	{
		Speed = 0.0f;
		ProjectileMovementComponent->InitialSpeed = 0.0f;
		ProjectileMovementComponent->MaxSpeed = 0.0f;
		return;
	}
	else
	{
		Speed = _Value;
		ProjectileMovementComponent->InitialSpeed = _Value;
		ProjectileMovementComponent->MaxSpeed = _Value;
	}
}

void AAllBulletBase::SetCollisionSize(float _Value)
{
	if (_Value < 0.0f) _Value = 0.0f;


	CollisionComponent->InitSphereRadius(_Value);
}

void AAllBulletBase::SetLifeTime(float _LifeTime)
{
	// SetActive(false) 되면 처리할거 알아서 다 해줌 return만 하면 됨
	if (_LifeTime < 0.0f)
	{
		_LifeTime = 0.0f;
		return;
	}
	

	TimerHandleFunc_DeActiveAfterLifeTime(_LifeTime);
}

void AAllBulletBase::TimerHandleFunc_DeActiveAfterLifeTime(float _LifeTime)
{
	FTimerDelegate TimerDel;
	TimerDel.BindLambda([this, _LifeTime]()
		{
			this->SetActive(false, "NoCollision");
			
			if (GetWorld()->GetTimerManager().IsTimerActive(TimerHandle_LifeTime) == true)
			{
				GetWorld()->GetTimerManager().ClearTimer(TimerHandle_LifeTime);
			}
		}
	);

	GetWorld()->GetTimerManager().SetTimer(
		TimerHandle_LifeTime,
		TimerDel,
		_LifeTime,
		false
	);
}

void AAllBulletBase::FireInDirection(const FVector& _Value)
{
	// 방향만 설정해주면 알아서 날아감
	ProjectileMovementComponent->Velocity = _Value * ProjectileMovementComponent->InitialSpeed;
}

void AAllBulletBase::HighAngleFire(const FVector& _StartLoc, const FVector& _DestLoc, const float& _ArcParam, bool _DrawDebugLine)
{
	UWorld* World = GetWorld();
	FVector tmpVelocity;

	if (World == nullptr) return;

	UGameplayStatics::SuggestProjectileVelocity_CustomArc
	(
		World,
		tmpVelocity,
		_StartLoc,
		_DestLoc,
		0.0f,
		_ArcParam
	);


	ProjectileMovementComponent->ProjectileGravityScale = 1.0f;
	ProjectileMovementComponent->Velocity = tmpVelocity;

	// 여기까지 해야지 투사체 속도가 정상적으로 입력됨.
	ProjectileMovementComponent->InitialSpeed = tmpVelocity.Size();
	ProjectileMovementComponent->MaxSpeed = tmpVelocity.Size();


	// 궤도 시각화 디버그
	if (_DrawDebugLine == true)
	{		
		float SimulateTime = 10.0f;
		float TimeStep = .01f;
		FVector SimulatedLoc = _StartLoc;
		FVector SimulatedVel = tmpVelocity;
		FVector Gravity(0.0f, 0.0f, World->GetGravityZ());

		for (float i = 0.0f; i < SimulateTime; i += TimeStep)
		{
			FVector NextLoc = SimulatedLoc + SimulatedVel * TimeStep + 0.5f * Gravity * TimeStep * TimeStep;
			SimulatedVel += Gravity * TimeStep;

			DrawDebugLine(World, SimulatedLoc, NextLoc, FColor::Green, false, 5.0f, 0, 2.0f);

			SimulatedLoc = NextLoc;
		}
	}
}

void AAllBulletBase::SetMoveToLocLerp(FVector _StartLoc, FVector _EndLoc, float _TotalTime, int _fps, float _GravityScale, bool _Active)
{
	if (ProjectileMovementComponent == nullptr)
	{
		ProjectileMovementComponent = GetProjectileMovementComponent();
	}

	LerpMove_CurTime = 0.0f;
	LerpMove_TotalTime = _TotalTime;
	LerpMove_FPS = _fps;
	LerpMove_MoveTimeRatio = 0.0f;
	LerpMove_StartLoc = _StartLoc;
	LerpMove_EndLoc = _EndLoc;
	LerpMove_IsMoving = _Active;
	ProjectileMovementComponent->ProjectileGravityScale = _GravityScale;

	TimerHandleFunc_RunMoveToLocLerp();
}

void AAllBulletBase::TimerHandleFunc_RunMoveToLocLerp()
{
	// 120FPS(0.00833f), 75FPS(0.0133f)
	float tmptimeinterval = 1.0f / (float)LerpMove_FPS;
	LerpMove_TimeInterval = tmptimeinterval;

	GetWorldTimerManager().SetTimer
	(
		TimerHandle_MoveToLocLerp,
		this,
		&AAllBulletBase::MoveToLocLerp,
		tmptimeinterval, 
		true
	);
}

void AAllBulletBase::MoveToLocLerp()
{
	if (LerpMove_IsMoving == false)
	{
		GetWorldTimerManager().ClearTimer(TimerHandle_MoveToLocLerp);
		LerpMove_TimeInterval = 0.0f;
		LerpMove_IsMoving = false;
		LerpMove_CurTime = 0.0f;
		LerpMove_TotalTime = 0.0f;
		LerpMove_StartLoc = FVector::ZeroVector;
		LerpMove_EndLoc = FVector::ZeroVector;
		return;
	}


	// 혹시 모를 움직임 확실히 멈추기
	GetProjectileMovementComponent()->StopMovementImmediately();

	LerpMove_CurTime += LerpMove_TimeInterval;
	LerpMove_MoveTimeRatio = LerpMove_CurTime / LerpMove_TotalTime;

	// 목적지에 도착했으면
	if (LerpMove_CurTime >= LerpMove_TotalTime)
	{
		// 변수 초기화
		LerpMove_IsMoving = false;
		LerpMove_CurTime = 0.0f;
		LerpMove_TotalTime = 0.0f;
		LerpMove_StartLoc = FVector::ZeroVector;
		LerpMove_EndLoc = FVector::ZeroVector;

		// 타이머 클리어
		GetWorldTimerManager().ClearTimer(TimerHandle_MoveToLocLerp);

		// 일정 시간 이후에 중력 활성화
		GetWorldTimerManager().SetTimer
		(
			LerpMove_TimerHandle,
			this,
			&AAllBulletBase::SetGravity,
			1.0f,
			false,
			LerpMove_GravityActiveTimeLatency
		);
	}
	else
	{
		FVector NewLoc = FMath::Lerp(LerpMove_StartLoc, LerpMove_EndLoc, LerpMove_MoveTimeRatio);
		SetActorLocation(NewLoc);
	}
}

void AAllBulletBase::SetGravity()
{
	if (ProjectileMovementComponent == nullptr)
	{
		ProjectileMovementComponent = GetProjectileMovementComponent();
	}

	ProjectileMovementComponent->ProjectileGravityScale = 0.33f;

	GetWorldTimerManager().ClearTimer(LerpMove_TimerHandle);
}

void AAllBulletBase::SetHomingTarget(AActor* _TargetActor, float _HomingPower)
{
	if (_TargetActor == nullptr)
	{
		Target = nullptr;
		ProjectileMovementComponent->HomingTargetComponent = nullptr;
		ProjectileMovementComponent->bIsHomingProjectile = false;
		ProjectileMovementComponent->HomingAccelerationMagnitude = 0.0f;
	}
	else
	{
		UPrimitiveComponent* tmpComp = Cast<UPrimitiveComponent>(_TargetActor->GetRootComponent());

		Target = _TargetActor;
		ProjectileMovementComponent->HomingTargetComponent = tmpComp;
		ProjectileMovementComponent->bIsHomingProjectile = true;
		ProjectileMovementComponent->HomingAccelerationMagnitude = _HomingPower;
	}
}

void AAllBulletBase::NotifyHit(UPrimitiveComponent* MyComp, AActor* Other, UPrimitiveComponent* OtherComp, bool bSelfMoved, FVector HitLocation, FVector HitNormal, FVector NormalImpulse, const FHitResult& Hit)
{
	//GEngine->AddOnScreenDebugMessage(-1, 1, FColor::Red, TEXT("AllBulletBase::NotifyHit:") + Other->GetName());
	//GEngine->AddOnScreenDebugMessage(-1, 1, FColor::Red, TEXT("OnHit + ") + Other->GetName());

	if (Other != nullptr)
	{
		FVector tmpCurLoc = GetActorLocation();
		FVector tmpCurForwardVec = GetActorForwardVector();
		FRotator tmpRotator = GetActorRotation();

		AAllCharacterBase* tmpCharacter = Cast<AAllCharacterBase>(Other);
		if (tmpCharacter != nullptr)
		{
			FVector tmpUpVec = tmpCharacter->GetActorUpVector();
			FVector tmpRightVec = tmpCharacter->GetActorRightVector();

			float tmpDamage = Damage;
			if (DamageDecreaseInfo.IsUseBulletDamageDecreasePerDistance == true)
			{
				float tmpLength = FVector::Distance(GetActorLocation(), FiredLocation);
				if (tmpLength > DamageDecreaseInfo.DecreaseActiveMinLength)
				{
					float tmpRatio = 1.0f - ((tmpLength - DamageDecreaseInfo.DecreaseActiveMinLength) / 100.0f) * DamageDecreaseInfo.DamageDecreaseRatioPer1Meter; // 1미터 기준

					// 최소 대미지 감소율 적용
					if (tmpRatio <= DamageDecreaseInfo.DecreaseMaxValue)
					{
						tmpRatio = DamageDecreaseInfo.DecreaseMaxValue;
						tmpDamage = tmpDamage * tmpRatio;
					}
					else
					{
						tmpDamage = tmpDamage * tmpRatio;
					}
				}
			}

			tmpCharacter->CalculateCurHPWithDamage(-tmpDamage, tmpCurLoc, tmpUpVec, tmpRightVec);
		}

		SetActive(false, FName("NoCollision"));
	}
}