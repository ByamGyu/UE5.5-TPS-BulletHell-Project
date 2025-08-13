#include "Enemy_Boss_Final.h"
#include "Enemy_Boss_FinalAniminstance.h"
#include "ObjectPoolSubsystem.h"

#include "AIC_Base.h"
#include "BehaviorTree/BehaviorTree.h"
#include "BehaviorTree/BlackboardData.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "AC_BulletSpawner.h"

#include "MyPlayerController.h"
#include "MotionWarpingComponent.h"



AEnemy_Boss_Final::AEnemy_Boss_Final()
{
	PrimaryActorTick.bCanEverTick = false;


	static ConstructorHelpers::FObjectFinder<USkeletalMesh> SM(TEXT("/Game/SciFi_MonsterHunter/Mesh/SK_SciFi_MonsterHunter_Skin1"));
	if (SM.Succeeded()) GetMesh()->SetSkeletalMesh(SM.Object);

	static ConstructorHelpers::FClassFinder<UEnemy_Boss_FinalAniminstance> ABP(TEXT("/Game/MyFolder/EnemyCharacters/Boss_Final/ABP_Boss_Final_C"));
	if (ABP.Succeeded())
	{
		GetMesh()->SetAnimInstanceClass(ABP.Class);
		AnimInst = Cast<UEnemy_Boss_FinalAniminstance>(GetMesh()->GetAnimInstance());
	}

	MonsterName = FName("Hunter");

	BossPatternInfo_CurPhase = 1;
	BossPatternInfo_MaxPhase = 3;
}

void AEnemy_Boss_Final::BeginPlay()
{
	Super::BeginPlay();


	if (AnimInst == nullptr) AnimInst = Cast<UEnemy_Boss_FinalAniminstance>(GetMesh()->GetAnimInstance());

	ObjectPoolSubsystem = GetWorld()->GetSubsystem<UObjectPoolSubsystem>();


	TargetPlayerController = GetTargetPlayerController();
}

void AEnemy_Boss_Final::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void AEnemy_Boss_Final::Dead(const FVector _AttackerLocation, bool _IsRandomPlayDeathAnim)
{
	// 재생중인 모든 애니메이션 정지
	if (IsValid(AnimInst))
	{
		AnimInst->StopAllMontages(0.1);
	}

	// 탄환 스폰 정지
	if (IsValid(BulletSpawner))
	{
		BulletSpawner->StopAllTimerHandler();
	}

	AAIController* tmpAIController = Cast<AAIController>(GetController());

	// 포커스 풀기, 모션워핑 정보 지우기
	if (tmpAIController != nullptr)
	{
		tmpAIController->ClearFocus(EAIFocusPriority::Default);
		MotionWarpingComponent->RemoveWarpTarget("WarpTarget");
	}

	if (BossPatternInfo_CurPhase >= BossPatternInfo_MaxPhase)
	{
		SetState(EENEMY_STATE::DEAD);

		// 진짜 죽음
		GetMesh()->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		GetCapsuleComponent()->SetCollisionEnabled(ECollisionEnabled::NoCollision);

		// 인공지능 비활성화		
		if (tmpAIController != nullptr)
		{
			//GEngine->AddOnScreenDebugMessage(-1, 1, FColor::Red, TEXT("Enemy_Boss_Final::Dead(FVector): Stop AI"));
			tmpAIController->GetBrainComponent()->StopLogic("");
		}

		// 죽는 애니메이션 재생
		PlayDeathAnimation(_AttackerLocation, _IsRandomPlayDeathAnim);

		// 액터 파괴 타이머 실행
		TimerHandleFunc_RunDestroyActor();

		// 모든 보스 탄환 비활성화 시키기
		if (IsValid(BulletSpawner))
		{
			BulletSpawner->StopAllBulletsByType(ESTOPBULLETTYPE::STOPALLBOSSBULLETS);
		}
	}
	else
	{
		// 피직스 콜리전 비활성화 (활성화는 노티파이에서 해주고 있음)
		GetMesh()->SetCollisionEnabled(ECollisionEnabled::NoCollision);

		// 일정 시간 이후 체력 회복
		TimerHandleFunc_RunChangePhaseRecoverAllHP();

		// 보스 페이즈 정보 수정하고 관련 UI 애니메이션 재생
		BossPatternChangePhase(BossPatternInfo_CurPhase);
	}
}

void AEnemy_Boss_Final::PlayDeathAnimation(const FVector _AttackerLocation, bool _IsRandomPlayDeathAnim)
{
	if (Cast<AAIController>(GetController()) != nullptr)
	{
		Cast<AAIController>(GetController())->ClearFocus(EAIFocusPriority::Default);
	}


	UCharacterMovementComponent* tmpMC = Cast<UCharacterMovementComponent>(GetMovementComponent());
	if (tmpMC != nullptr)
	{
		if (tmpMC->MovementMode == EMovementMode::MOVE_Walking)
		{
			// 지상에 있을 때 죽는 애니메이션 재생
			MyPlayAnimMontageByName("AM_Death_Ground", 1.0f);
		}
		else if (tmpMC->MovementMode == EMovementMode::MOVE_Flying ||
			tmpMC->MovementMode == EMovementMode::MOVE_Falling)
		{
			// 공중에 있을 때 죽는 애니메이션 재생
			MyPlayAnimMontageByName("AM_Death_Fly", 1.0f);
		}
	}
}

void AEnemy_Boss_Final::CalculateCurHPWithDamage(const int _Damage, const FVector _AttackerLoc, const FVector _AttackerUpVector, const FVector _AttackerRightVector)
{
	Super::CalculateCurHPWithDamage(_Damage, _AttackerLoc, _AttackerUpVector, _AttackerRightVector);


	if (IsValid(GetTargetPlayerController()))
	{
		TargetPlayerController->UIBossHPBar_SetHPBar_Ratio(HPRatio);
	}
}

void AEnemy_Boss_Final::SetActive(const bool _Value)
{
	Super::SetActive(_Value);
}

void AEnemy_Boss_Final::BossPatternChangePhase(int _Value)
{
	if (_Value < 0 || 
		_Value > BossPatternInfo_MaxPhase) return;
	

	// 보스 체력바 흔들기
	if (IsValid(TargetPlayerController))
	{
		TargetPlayerController->UIBossHPBar_PlayAnim_PhaseFinish_Shaking(_Value);
	}

	// 모든 보스 탄환 비활성화 시키기
	if (IsValid(BulletSpawner))
	{
		BulletSpawner->StopAllBulletsByType(ESTOPBULLETTYPE::STOPALLBOSSBULLETS);
	}

	// 보스 페이즈++
	BossPatternInfo_CurPhase++;

	// BB의 페이즈 정보 수정해주기
	AAIC_Base* tmpAIC = Cast<AAIC_Base>(GetController());
	if (IsValid(tmpAIC))
	{
		tmpAIC->GetBlackboardComponent()->SetValueAsInt(FName("PhaseInfo"), BossPatternInfo_CurPhase);
	}

	// 페이즈 전환 애니메이션은 BT에서 하는 걸로
}

AMyPlayerController* AEnemy_Boss_Final::GetTargetPlayerController()
{
	if (IsValid(TargetPlayerController) == false)
	{
		AMyPlayerController* tmpPlayerController = Cast<AMyPlayerController>(UGameplayStatics::GetPlayerController(GetWorld(), 0));
		if (tmpPlayerController != nullptr)
		{
			TargetPlayerController = tmpPlayerController;
			return TargetPlayerController;
		}
	}
	
	return TargetPlayerController;
}

void AEnemy_Boss_Final::TimerHandleFunc_RunDestroyActor()
{
	if (IsValid(GetTargetPlayerController()))
	{
		TargetPlayerController->UIBossHPBar_PlayAnim_PhaseFinish_Shaking(BossPatternInfo_MaxPhase);
	}

	if (GetWorld() == nullptr) return;


	GetWorld()->GetTimerManager().SetTimer(
		TimerHandle_RunDestroyActor,
		this,
		&AEnemy_Boss_Final::DestroyActor,
		DestroyActorAfterTime,
		false
	);
}

void AEnemy_Boss_Final::DestroyActor()
{
	// 보스 체력바 UI 제거해주기
	if (IsValid(GetTargetPlayerController()))
	{
		TargetPlayerController->UIBossHPBar_PlayAnim_AllPadeInOut(false);
	}

	// 모든 보스 탄환 비활성화 시키기
	if (IsValid(BulletSpawner))
	{
		BulletSpawner->StopAllBulletsByType(ESTOPBULLETTYPE::STOPALLBOSSBULLETS);
	}

	// 타이머 제거해주기
	if (IsValid(GetWorld()))
	{
		GetWorld()->GetTimerManager().ClearTimer(TimerHandle_RunDestroyActor);
	}

	Destroy();
}

void AEnemy_Boss_Final::TimerHandleFunc_RunChangePhaseRecoverAllHP()
{
	if (IsValid(GetWorld()) == false) return;

	GetWorld()->GetTimerManager().SetTimer(
		TimerHandle_ChangePhaseRecoverAllHP,
		this,
		&AEnemy_Boss_Final::ChangePhaseRecoverAllHP,
		ChangePhaseRecoverAllHPTime,
		false
	);
}

void AEnemy_Boss_Final::ChangePhaseRecoverAllHP()
{
	if (IsValid(GetWorld()))
	{
		GetWorld()->GetTimerManager().ClearTimer(TimerHandle_ChangePhaseRecoverAllHP);
	}

	SetCurHP(MaxHP);
}
