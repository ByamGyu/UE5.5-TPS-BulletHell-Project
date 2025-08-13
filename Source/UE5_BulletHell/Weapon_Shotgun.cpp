#include "Weapon_Shotgun.h"
#include "ObjectPoolSubsystem.h"
#include "SoundManagerSubsystem.h"
#include "EffectManagerSubsystem.h"
#include "AC_BulletSpawner.h"
#include "Engine/Blueprint.h"
#include "Kismet/KismetMathLibrary.h"



AWeapon_Shotgun::AWeapon_Shotgun()
{
	static ConstructorHelpers::FObjectFinder<USkeletalMesh> SM(TEXT("/Game/SF_Weapon(ShotgunSMG)/ShotGun/SCIFIWP2_Shotgun_Base.SCIFIWP2_Shotgun_Base"));
	if (SM.Succeeded())
	{
		Mesh->SetSkeletalMesh(SM.Object);
	}

	WeaponName = FName("Weapon_Shotgun");


	SetActorScale3D(FVector(1.0f, 1.0f, 1.0f));
	SetActorRotation(FRotator(0.0f, 0.0f, 0.0f));

	WeaponType = EEQUIPMENT_STATE::SHOTGUN;

	DamageMultiply = 1.0f;
	MaxAmmo = 5;
	CurAmmo = MaxAmmo;

	ReloadTime = 3.0f;
	FireIntervalTime = 0.5f;
	CanFire = true;

	// 분산도 (0.1만 넘어가도 파멸적으로 변함! 조심!)
	Dispersion = 0.15f;
	Exponent = 3.0f;

	if (Mesh != nullptr)
	{
		if (Mesh->DoesSocketExist(TEXT("MuzzleFlash")) == true) Socket_MuzzleFlash = Mesh->GetSocketByName(TEXT("MuzzleFlash"));
		//if (Mesh->DoesSocketExist(TEXT("IK_HandL")) == true) Socket_IKHandL = Mesh->GetSocketByName(TEXT("IK_HandL"));
	}

	NS_MuzzleFlash_Name = "";
	PS_MuzzleFlash_Name = "PlayerCharacter_MuzzleFlash_Shotgun";

	// 탄환 스포너 컴포넌트 달아주기(노티파이에서도 사용할 수 있음)
	BulletSpawner = CreateDefaultSubobject<UAC_BulletSpawner>(TEXT("AC_BulletSpawner"));
}

void AWeapon_Shotgun::BeginPlay()
{
	Super::BeginPlay();
}

void AWeapon_Shotgun::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void AWeapon_Shotgun::WeaponFire(FVector _ImpactLocation, bool _IsAiming, float _DamageMultiply)
{
	if (CurAmmo <= 0)
	{
		if (GEngine != nullptr) GEngine->AddOnScreenDebugMessage(-1, 3, FColor::Red, TEXT("Weapon_Shotgun::WeaponFire: CurAmmo Is Zero"));
	}

	// 탄환 발사 액터 컴포넌트를 통해서 탄환 발사하기
	if (BulletSpawner != nullptr)
	{
		if (CurAmmo > 0 && CurAmmo <= MaxAmmo)
		{
			FVector MuzzleFlashLoc = Mesh->GetSocketLocation("MuzzleFlash");
			FVector MuzzleForwardLoc = Mesh->GetSocketLocation("ForwardSocket");
			FRotator ForwarRot = UKismetMathLibrary::FindLookAtRotation(MuzzleFlashLoc, MuzzleForwardLoc);

			FVector tmpDir = (_ImpactLocation - MuzzleFlashLoc).GetSafeNormal();

			// 탄환 컴포넌트에서 탄환 발사
			BulletSpawner->RangeWeapon_Shotgun_Fire(BulletClass, 10, MuzzleFlashLoc, tmpDir, _DamageMultiply, Dispersion, Exponent, _IsAiming);

			// 효과음 매니저에서 발사 효과음 재생
			if (SoundManagerSubsystem != nullptr)
			{
				SoundManagerSubsystem->PlaySEAtLocation("SE_PlayerCharacter_Shotgun_Fire", GetActorLocation());
			}

			// 이펙트 매니저에서 총구 이펙트 스폰
			if (PS_MuzzleFlash_Name != "" && EffectManagerSubsystem != nullptr)
			{
				EffectManagerSubsystem->SpawnEffectAttached
				(
					"PlayerCharacter_MuzzleFlash_Shotgun",
					this->GetRootComponent(),
					"MuzzleFlash",
					FVector::ZeroVector,
					ForwarRot,
					FVector(0.5f, 0.5f, 0.5f)
				);
			}		
		}
	}

	Super::WeaponFire(_ImpactLocation, _IsAiming, _DamageMultiply);
}
