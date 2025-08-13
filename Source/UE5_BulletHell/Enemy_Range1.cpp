#include "Enemy_Range1.h"

#include "Enemy_Range1AnimInstance.h"
#include "Kismet/KismetMathLibrary.h"

#include "ObjectPoolSubsystem.h"
#include "MyMaths.h"

#include "AIController.h"
#include "BrainComponent.h"



AEnemy_Range1::AEnemy_Range1()
{
	PrimaryActorTick.bCanEverTick = false;


	static ConstructorHelpers::FObjectFinder<USkeletalMesh> SM(TEXT("/Game/ParagonMinions/Characters/Minions/Dusk_Minions/Meshes/Minion_Lane_Ranged_Dusk"));
	if (SM.Succeeded()) GetMesh()->SetSkeletalMesh(SM.Object);

	static ConstructorHelpers::FClassFinder<UEnemy_Range1AnimInstance> ABP(TEXT("/Game/MyFolder/EnemyCharacters/Range1/ABP_Enemy_Range1_C"));
	if (ABP.Succeeded())
	{
		GetMesh()->SetAnimInstanceClass(ABP.Class);
		AnimInst = Cast<UEnemy_Range1AnimInstance>(GetMesh()->GetAnimInstance());
	}

	MonsterName = FName("Enemy_Range1");
}

void AEnemy_Range1::BeginPlay()
{
	Super::BeginPlay();

	if (AnimInst == nullptr) AnimInst = Cast<UEnemy_Range1AnimInstance>(GetMesh()->GetAnimInstance());


	ObjectPoolSubsystem = GetWorld()->GetSubsystem<UObjectPoolSubsystem>();
}

void AEnemy_Range1::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void AEnemy_Range1::CalculateCurHPWithDamage(const int _Damage, const FVector _AttackerLoc, const FVector _AttackerUpVector, const FVector _AttackerRightVector)
{
	Super::CalculateCurHPWithDamage(_Damage, _AttackerLoc, _AttackerUpVector, _AttackerRightVector);


	if (CurHP > 0.0f) ActiveDamagedOverlayMaterial();
}

void AEnemy_Range1::Dead(const FVector _AttackerLocation, bool _IsRandomPlayDeathAnim)
{
	Super::Dead(_AttackerLocation, _IsRandomPlayDeathAnim);
}

void AEnemy_Range1::PlayDeathAnimation(const FVector _AttackerLocation, bool _IsRandomPlayDeathAnim)
{
	Super::PlayDeathAnimation(_AttackerLocation, _IsRandomPlayDeathAnim);
}

void AEnemy_Range1::SetActive(const bool _Value)
{
	Super::SetActive(_Value);
}
