#include "Enemy_Siege1.h"
#include "Enemy_Siege1AnimInstance.h"
#include "ObjectPoolSubsystem.h"



AEnemy_Siege1::AEnemy_Siege1()
{
	PrimaryActorTick.bCanEverTick = false;


	static ConstructorHelpers::FObjectFinder<USkeletalMesh> SM(TEXT("/Game/ParagonMinions/Characters/Minions/Dusk_Minions/Meshes/Minion_Lane_Siege_Dusk"));
	if (SM.Succeeded()) GetMesh()->SetSkeletalMesh(SM.Object);

	static ConstructorHelpers::FClassFinder<UEnemy_Siege1AnimInstance> ABP(TEXT("/Game/MyFolder/EnemyCharacters/Siege1/ABP_Enemy_Siege1_C"));
	if (ABP.Succeeded())
	{
		GetMesh()->SetAnimInstanceClass(ABP.Class);
		AnimInst = Cast<UEnemy_Siege1AnimInstance>(GetMesh()->GetAnimInstance());
	}

	MonsterName = FName("Enemy_Siege1");
}

void AEnemy_Siege1::BeginPlay()
{
	Super::BeginPlay();


	if (AnimInst == nullptr) AnimInst = Cast<UEnemy_Siege1AnimInstance>(GetMesh()->GetAnimInstance());

	ObjectPoolSubsystem = GetWorld()->GetSubsystem<UObjectPoolSubsystem>();
}

void AEnemy_Siege1::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void AEnemy_Siege1::CalculateCurHPWithDamage(const int _Damage, const FVector _AttackerLoc, const FVector _AttackerUpVector, const FVector _AttackerRightVector)
{
	Super::CalculateCurHPWithDamage(_Damage, _AttackerLoc, _AttackerUpVector, _AttackerRightVector);


	if (CurHP > 0.0f) ActiveDamagedOverlayMaterial();
}
