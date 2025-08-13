#include "Enemy_Melee1.h"

#include "Enemy_Melee1AnimInstance.h"
#include "Kismet/KismetMathLibrary.h"

#include "ObjectPoolSubsystem.h"
#include "MyMaths.h"

#include "AIController.h"
#include "BrainComponent.h"



AEnemy_Melee1::AEnemy_Melee1()
{
	PrimaryActorTick.bCanEverTick = false;


	static ConstructorHelpers::FObjectFinder<USkeletalMesh> SM(TEXT("/Game/ParagonMinions/Characters/Minions/Dusk_Minions/Meshes/Minion_Lane_Melee_Dusk"));
	if (SM.Succeeded()) GetMesh()->SetSkeletalMesh(SM.Object);

	static ConstructorHelpers::FClassFinder<UEnemy_Melee1AnimInstance> ABP(TEXT("/Game/MyFolder/EnemyCharacters/Melee1/ABP_Enemy_Melee1_C"));
	if (ABP.Succeeded())
	{
		GetMesh()->SetAnimInstanceClass(ABP.Class);
		AnimInst = Cast<UEnemy_Melee1AnimInstance>(GetMesh()->GetAnimInstance());
	}

	MonsterName = FName("Enemy_Melee1");
}

void AEnemy_Melee1::BeginPlay()
{
	Super::BeginPlay();


	if (AnimInst == nullptr) AnimInst = Cast<UEnemy_Melee1AnimInstance>(GetMesh()->GetAnimInstance());

	ObjectPoolSubsystem = GetWorld()->GetSubsystem<UObjectPoolSubsystem>();
}

void AEnemy_Melee1::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void AEnemy_Melee1::CalculateCurHPWithDamage(const int _Damage, const FVector _AttackerLoc, const FVector _AttackerUpVector, const FVector _AttackerRightVector)
{
	Super::CalculateCurHPWithDamage(_Damage, _AttackerLoc, _AttackerUpVector, _AttackerRightVector);


	if (CurHP > 0.0f) ActiveDamagedOverlayMaterial();
}

void AEnemy_Melee1::Dead(const FVector _AttackerLocation, bool _IsRandomPlayDeathAnim)
{
	Super::Dead(_AttackerLocation, _IsRandomPlayDeathAnim);
}

void AEnemy_Melee1::PlayDeathAnimation(const FVector _AttackerLocation, bool _IsRandomPlayDeathAnim)
{
	Super::PlayDeathAnimation(_AttackerLocation, _IsRandomPlayDeathAnim);
}

void AEnemy_Melee1::SetActive(const bool _Value)
{
	Super::SetActive(_Value);
}
