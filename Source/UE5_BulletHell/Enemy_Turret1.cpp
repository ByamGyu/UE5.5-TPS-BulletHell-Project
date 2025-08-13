#include "Enemy_Turret1.h"

#include "Turret1AnimInstance.h"
#include "Kismet/KismetMathLibrary.h"

#include "ObjectPoolSubsystem.h"
#include "AC_BulletSpawner.h"

#include "AIController.h"
#include "BrainComponent.h"



AEnemy_Turret1::AEnemy_Turret1()
{
	PrimaryActorTick.bCanEverTick = true;


	static ConstructorHelpers::FObjectFinder<USkeletalMesh> SM(TEXT("/Game/ParagonProps/Turrets/Turrets_inhibitors/Meshes/Turret_Dark_GDC.Turret_Dark_GDC"));
	if (SM.Succeeded()) GetMesh()->SetSkeletalMesh(SM.Object);

	static ConstructorHelpers::FClassFinder<UTurret1AnimInstance> ABP(TEXT("/Game/ParagonProps/Turrets/Turrets_inhibitors/Animations/Turret_AnimBP.Turret_AnimBP_C"));
	if (ABP.Succeeded())
	{
		GetMesh()->SetAnimInstanceClass(ABP.Class);
		AnimInst = Cast<UTurret1AnimInstance>(GetMesh()->GetAnimInstance());
	}

	MonsterName = FName("Enemy_Turret1");

	BulletSpeed = 1500.0f;

	CurRotatLerpCalculTime = 0.0f;
	MaxRotatLerpCalculTime = 1.0f;
}

void AEnemy_Turret1::BeginPlay()
{
	Super::BeginPlay();


	if (AnimInst == nullptr) AnimInst = Cast<UTurret1AnimInstance>(GetMesh()->GetAnimInstance());

	ObjectPoolSubsystem = GetWorld()->GetSubsystem<UObjectPoolSubsystem>();

	TargetLastLoc = FVector(GetActorLocation() + this->GetActorForwardVector() * 1000.0f);
	TargetJustBeforeLoc = TargetLastLoc;
}

void AEnemy_Turret1::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);


	CalculTargetActorLocation(DeltaTime);
	CalculDistanceToTargetActor();
}

void AEnemy_Turret1::AimingTargetActor()
{
	if (Target == nullptr) return;

	SetAiming(true);
}

void AEnemy_Turret1::FireToTargetActor()
{
	if (Target == nullptr) return;

	SetAiming(true);
	SetIsFiring(true);
	Fire();
}

void AEnemy_Turret1::Dead(const FVector _AttackerLocation, bool _IsRandomPlayDeathAnim)
{
	Super::Dead(_AttackerLocation, _IsRandomPlayDeathAnim);


}

void AEnemy_Turret1::PlayDeathAnimation(const FVector _AttackerLocation, bool _IsRandomPlayDeathAnim)
{
	Super::PlayDeathAnimation(_AttackerLocation, _IsRandomPlayDeathAnim);
}

void AEnemy_Turret1::SetActive(const bool _Value)
{
	Super::SetActive(_Value);


	if (_Value == false)
	{
		PrimaryActorTick.bCanEverTick = false;
		SetActorTickEnabled(false);
	}
	else if (_Value == true)
	{
		PrimaryActorTick.bCanEverTick = true;
		SetActorTickEnabled(true);
	}
}

void AEnemy_Turret1::Fire()
{
	if (Target == nullptr) return;
	if (AnimInst == nullptr) return;

	int tmpLength = 0.0f;
	tmpLength = MyPlayAnimMontageByName("AM_Turret_Fire_Single", 1.0f);

	// 발사했으면 발사를 결정하는 변수 초기화
	// Aiming = false // 이거는 조준은 계속 하고있어야 함
	IsFiring = false;
}

void AEnemy_Turret1::FireHoming()
{
	if (Target == nullptr) return;

	GEngine->AddOnScreenDebugMessage(-1, 1, FColor::Red, TEXT("Enemy_Turret1::FireHoming() Call"));

	FVector tmpStartLoc = GetMesh()->GetSocketLocation(FName("MuzzleFlash"));
	FVector tmpTargetLoc = Target->GetActorLocation();
	FVector tmpDir = (tmpTargetLoc - tmpStartLoc).GetSafeNormal();

	if (ObjectPoolSubsystem != nullptr)
	{
		//ABullet_TurretHoming* tmpBullet = ObjectPoolSubsystem->GetBulletTurretHoming();
		//if (tmpBullet != nullptr)
		//{
		//	tmpBullet->SetActorLocation(tmpStartLoc);
		//	tmpBullet->SetActive(true, FName("EnemyAttack"), 5.0f);
		//	tmpBullet->SetSpeed(BulletSpeed / 2);
		//	tmpBullet->SetDamage(BulletDamage);

		//	if (Target != nullptr)
		//	{
		//		UPrimitiveComponent* tmpUPrimitiveCompo = Cast<UPrimitiveComponent>(Target->GetComponentByClass(UPrimitiveComponent::StaticClass()));

		//		tmpBullet->SetTarget(tmpUPrimitiveCompo);
		//	}
		//	else
		//	{
		//		tmpBullet->SetTarget(nullptr);
		//		tmpBullet->FireInDirection(tmpDir);
		//	}
		//}
		//else GEngine->AddOnScreenDebugMessage(-1, 1, FColor::Red, TEXT("Enemy_Turret1::FireHoming() Bullet is nullptr!!!"));
	}
	else GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Red, TEXT("Enemy_Turret1::FireHoming() ObjectPoolSubsystem is nullptr!!!"));
}

void AEnemy_Turret1::SetAiming(bool _Value)
{
	Aiming = _Value;

	if (_Value == false)
	{
		CurRotatLerpCalculTime = 0.0f;
		TargetJustBeforeLoc = TargetLastLoc;
	}
}

void AEnemy_Turret1::SetCurHP(const int _Value)
{
	// Super에서 수치계산 다 해줌, 여기서는 Dead()랑 State 해주면 될 듯
	Super::SetCurHP(_Value);
}

void AEnemy_Turret1::CalculateCurHPWithDamage(const int _Damage, const FVector _AttackerLoc, const FVector _AttackerUpVector, const FVector _AttackerRightVector)
{
	Super::CalculateCurHPWithDamage(_Damage, _AttackerLoc, _AttackerUpVector, _AttackerRightVector);


	if (CurHP > 0.0f) ActiveDamagedOverlayMaterial();
}

void AEnemy_Turret1::CalculDistanceToTargetActor()
{
	if (Target == nullptr) return;

	TargetLastLoc = Target->GetActorLocation();
	DistanceToTarget = this->GetDistanceTo(Target);
}

void AEnemy_Turret1::CalculTargetActorLocation(float _DeltaTime)
{
	if (Target == nullptr) return;

	// 타겟의 마지막 위치를 실시간으로 저장함
	TargetLastLoc = Target->GetActorLocation();
	CurRotatLerpCalculTime += _DeltaTime;

	if (Aiming == true)
	{
		// TargetLastLoc 값에 Lerp한 값을 넣어야 함

		// 회전 보간 시간을 넘었으면
		if (CurRotatLerpCalculTime >= MaxRotatLerpCalculTime)
		{
			CurRotatLerpCalculTime = MaxRotatLerpCalculTime;

			TargetLerpLoc = TargetLastLoc;
		}
		else // 회전 보간 중이면
		{
			float TimeRatio = CurRotatLerpCalculTime / MaxRotatLerpCalculTime;
			float tmpX = UKismetMathLibrary::Lerp(TargetJustBeforeLoc.X, TargetLastLoc.X, TimeRatio); // X
			float tmpY = UKismetMathLibrary::Lerp(TargetJustBeforeLoc.Y, TargetLastLoc.Y, TimeRatio); // Y
			float tmpZ = UKismetMathLibrary::Lerp(TargetJustBeforeLoc.Z, TargetLastLoc.Z, TimeRatio); // Z

			TargetLerpLoc = FVector(tmpX, tmpY, tmpZ);
		}
	}
}