#include "Weapon_Rifle.h"
#include "ObjectPoolSubsystem.h"
#include "SoundManagerSubsystem.h"
#include "EffectManagerSubsystem.h"
#include "AC_BulletSpawner.h"
#include "Engine/Blueprint.h"



AWeapon_Rifle::AWeapon_Rifle()
{
	static ConstructorHelpers::FObjectFinder<USkeletalMesh> SM(TEXT("/Script/Engine.SkeletalMesh'/Game/SF_Weapon(PistolRifle)/Battlerifle/SCIFIMP_Battlerifle_Mesh.SCIFIMP_Battlerifle_Mesh'"));
	if (SM.Succeeded())
	{
		Mesh->SetSkeletalMesh(SM.Object);
	}

	WeaponName = FName("Weapon_Rifle");

	// 크기 조절 (기본 크기가 너무 큼, 스나이퍼 라이플이라 해도 큼)
	SetActorScale3D(FVector(0.75f, 0.75f, 0.75f));
	SetActorRotation(FRotator(0.0f, 0.0f, 0.0f));

	WeaponType = EEQUIPMENT_STATE::RIFLE;

	DamageMultiply = 1.0f;
	MaxAmmo = 25;
	CurAmmo = MaxAmmo;

	ReloadTime = 2.5f;
	FireIntervalTime = 0.175f;
	CanFire = true;

	// 분산도 (0.1만 넘어가도 파멸적으로 변함! 조심!)
	Dispersion = 0.05f;
	Exponent = 3.0f;

	if (Mesh != nullptr)
	{
		if (Mesh->DoesSocketExist(TEXT("MuzzleFlash")) == true) Socket_MuzzleFlash = Mesh->GetSocketByName(TEXT("MuzzleFlash"));
		//if (Mesh->DoesSocketExist(TEXT("IK_HandL")) == true) Socket_IKHandL = Mesh->GetSocketByName(TEXT("IK_HandL"));
	}

	NS_MuzzleFlash_Name = "";
	PS_MuzzleFlash_Name = "PlayerCharacter_MuzzleFlash_Rifle";

	// 탄환 스포너 컴포넌트 달아주기(노티파이에서도 사용할 수 있음)
	BulletSpawner = CreateDefaultSubobject<UAC_BulletSpawner>(TEXT("AC_BulletSpawner"));
}

void AWeapon_Rifle::BeginPlay()
{
	Super::BeginPlay();
}

void AWeapon_Rifle::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void AWeapon_Rifle::WeaponFire(FVector _ImpactLocation, bool _IsAiming, float _DamageMultiply)
{
	if (CurAmmo <= 0)
	{
		GEngine->AddOnScreenDebugMessage(-1, 3, FColor::Red, TEXT("Weapon_Rifle::WeaponFire: CurAmmo Is Zero"));
	}
	
	// 탄환 발사 액터 컴포넌트를 통해서 탄환 발사하기
	if (BulletSpawner != nullptr)
	{
		//GEngine->AddOnScreenDebugMessage(-1, 3, FColor::Red, TEXT("Weapon_Rifle::WeaponFire: CurAmmo: ") + FString::FromInt(CurAmmo));

		if (CurAmmo > 0 && CurAmmo <= MaxAmmo)
		{
			FVector MuzzleFlashLoc = Mesh->GetSocketLocation("MuzzleFlash");
			FVector tmpDir = (_ImpactLocation - MuzzleFlashLoc).GetSafeNormal();

			// 탄환 컴포넌트에서 탄환 발사
			BulletSpawner->RangeWeapon_Rifle_Fire(BulletClass, MuzzleFlashLoc, tmpDir, _DamageMultiply, Dispersion, Exponent, _IsAiming);

			// 효과음 매니저에서 발사 효과음 재생
			if (SoundManagerSubsystem != nullptr)
			{
				if (GEngine != nullptr) SoundManagerSubsystem->PlaySEAtLocation("SE_PlayerCharacter_Rifle_Fire", GetActorLocation());
			}

			// 이펙트 매니저에서 총구 이펙트 스폰
			if (PS_MuzzleFlash_Name != "" && EffectManagerSubsystem != nullptr)
			{
				EffectManagerSubsystem->SpawnEffectAttached
				(
					"PlayerCharacter_MuzzleFlash_Rifle",
					this->GetRootComponent(),
					"MuzzleFlash",
					FVector::ZeroVector,
					FRotator::ZeroRotator,
					FVector(0.33f, 0.33f, 0.33f)
				);
			}
		}
	}

	Super::WeaponFire(_ImpactLocation, _IsAiming, _DamageMultiply);
}