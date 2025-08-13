#include "Enemy_SuicideBomber.h"
#include "Enemy_SuicideBomberAnimInstance.h"
#include "ObjectPoolSubsystem.h"



AEnemy_SuicideBomber::AEnemy_SuicideBomber()
{
	PrimaryActorTick.bCanEverTick = false;


	static ConstructorHelpers::FObjectFinder<USkeletalMesh> SM(TEXT("/Game/ParagonMinions/Characters/Buff/Buff_Blue/Meshes/Buff_Blue"));
	if (SM.Succeeded()) GetMesh()->SetSkeletalMesh(SM.Object);

	static ConstructorHelpers::FClassFinder<UEnemy_SuicideBomberAnimInstance> ABP(TEXT("/Game/MyFolder/EnemyCharacters/SuicideBomber/ABP_SuicideBomber_C"));
	if (ABP.Succeeded())
	{
		GetMesh()->SetAnimInstanceClass(ABP.Class);
		AnimInst = Cast<UEnemy_SuicideBomberAnimInstance>(GetMesh()->GetAnimInstance());
	}

	MonsterName = FName("Enemy_SuicideBomber");
}

void AEnemy_SuicideBomber::BeginPlay()
{
	Super::BeginPlay();


	if (AnimInst == nullptr) AnimInst = Cast<UEnemy_SuicideBomberAnimInstance>(GetMesh()->GetAnimInstance());

	ObjectPoolSubsystem = GetWorld()->GetSubsystem<UObjectPoolSubsystem>();
}

void AEnemy_SuicideBomber::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void AEnemy_SuicideBomber::CalculateCurHPWithDamage(const int _Damage, const FVector _AttackerLoc, const FVector _AttackerUpVector, const FVector _AttackerRightVector)
{
	Super::CalculateCurHPWithDamage(_Damage, _AttackerLoc, _AttackerUpVector, _AttackerRightVector);


	if (CurHP > 0.0f) ActiveDamagedOverlayMaterial();
}
