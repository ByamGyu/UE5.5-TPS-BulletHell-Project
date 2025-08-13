#include "Weapon_PlayerCharacterSword.h"
#include "STR_WeaponInfo.h"



AWeapon_PlayerCharacterSword::AWeapon_PlayerCharacterSword()
{
	PrimaryActorTick.bCanEverTick = false;


	SMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMesh"));
	static ConstructorHelpers::FObjectFinder<UStaticMesh> SM(TEXT("/Game/SF_Weapons_Melee/Models/SM_Sword_10"));
	if (SM.Succeeded())
	{
		SMesh->SetStaticMesh(SM.Object);
		SMesh->SetCollisionProfileName(FName("NoCollision"));
	}

	RootComponent = SMesh;

	WeaponName = FName("Weapon_Sword");
	CanAttack = true;

	WeaponType = EEQUIPMENT_STATE::SWORD;
}

void AWeapon_PlayerCharacterSword::BeginPlay()
{
	Super::BeginPlay();


	// DT에서 정보 가져오기
	if (DT_WeaponInfo != nullptr)
	{
		FSTR_WeaponInfo* tmpWeaponInfo;
		tmpWeaponInfo = DT_WeaponInfo->FindRow<FSTR_WeaponInfo>(WeaponName, FString(""));


		if (tmpWeaponInfo != nullptr)
		{
			if (tmpWeaponInfo->MeleeAttackInterval != -1.0f) MeleeAttackInterval = tmpWeaponInfo->MeleeAttackInterval;
		}
	}
}

void AWeapon_PlayerCharacterSword::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void AWeapon_PlayerCharacterSword::TimerHandleFunc_RunInitAttackInterval()
{
	GetWorld()->GetTimerManager().SetTimer(
		TimerHandle_InitAttackInterval,
		this,
		&AWeapon_PlayerCharacterSword::RunInitAttackInterval,
		MeleeAttackInterval,
		false
	);
}

void AWeapon_PlayerCharacterSword::RunInitAttackInterval()
{
	GetWorld()->GetTimerManager().ClearTimer(TimerHandle_UpdateCanFire);

	CanAttack = true;
}

void AWeapon_PlayerCharacterSword::SetMeleeWeaponAttackInterval(float _Value)
{
	if (_Value < 0.0f) _Value = 0.0f;

	MeleeAttackInterval = _Value;
}
