#include "AllMonsterBase.h"
#include "Animation/AnimInstance.h"
#include "AC_BulletSpawner.h"
#include "MyMaths.h"

#include "AIController.h"
#include "BrainComponent.h"
#include "BehaviorTree/BlackboardData.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "MotionWarpingComponent.h"

#include "DamageIndicator.h"
#include "Components/WidgetComponent.h"
#include "UI_MonsterHPBar.h"

#include "MonsterSpawner.h"
#include "MonsterDropScoreActor.h"



AAllMonsterBase::AAllMonsterBase()
{
	MonsterName = FName("");
	CurState = EENEMY_STATE::IDLE;
	IsActive = false;


	BulletSpawner = CreateDefaultSubobject<UAC_BulletSpawner>(TEXT("AC_BulletSpawner"));

	// HPBar 관련
	WidgetComponent = CreateDefaultSubobject<UWidgetComponent>(TEXT("WidgetComponent"));
	WidgetComponent->SetupAttachment(RootComponent); // 기본 위치(위치 조절은 BP에서 직접하기)
	WidgetComponent->SetWidgetSpace(EWidgetSpace::Screen);
	WidgetComponent->SetDrawSize(FVector2D(300.0f, 30.0f));
	WidgetComponent->SetTwoSided(true);
	static ConstructorHelpers::FClassFinder<UUserWidget> DamageWidgetClass(TEXT("/Game/MyFolder/UI/BP_UI_MonsterHPBar"));
	if (DamageWidgetClass.Succeeded())
	{
		WidgetComponent->SetWidgetClass(DamageWidgetClass.Class);
	}
}

void AAllMonsterBase::BeginPlay()
{
	Super::BeginPlay();


	static const FSoftObjectPath Path(TEXT("/Game/MyFolder/DataTables/DT_MonsterInfo.DT_MonsterInfo"));
	DT_MonsterInfo = Cast<UDataTable>(StaticLoadObject(UDataTable::StaticClass(), nullptr, *Path.ToString()));
	if (!DT_MonsterInfo && GEngine)
	{
		//GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Red, TEXT("AllMonsterBase::BeginPlay: Failed to load DT_MonsterInfo"));
	}


	ObjectPoolSubsystem = GetWorld()->GetSubsystem<UObjectPoolSubsystem>();

	if (DT_MonsterInfo != nullptr)
	{
		FSTR_MonsterInfo* tmpMonsterInfo;
		tmpMonsterInfo = DT_MonsterInfo->FindRow<FSTR_MonsterInfo>(MonsterName, FString(""));

		MaxHP = tmpMonsterInfo->MaxHP;
		CurHP = MaxHP;
		HPRatio = CurHP / MaxHP;

		DefaultDamage = tmpMonsterInfo->Damage;
		Damage = DefaultDamage;

		MoveSpeed = tmpMonsterInfo->MoveSpeed;
		if (GetMovementComponent() != nullptr) GetCharacterMovement()->MaxWalkSpeed = MoveSpeed;

		Score = tmpMonsterInfo->Score;

		RangeAttackInterval = tmpMonsterInfo->FireInterval;
		MeleeAttackInterval = tmpMonsterInfo->MeleeAttackInterval;

		NS_SpawnEffect = tmpMonsterInfo->NS_SpawnEffect;
		PS_SpawnEffect = tmpMonsterInfo->PS_SpawnEffect;

		// DT에서 애니메이션들 모두 가져오기
		InitAllAnimMontages();
	}

	// HPBar 변수에 저장하기
	UUI_MonsterHPBar* tmpHPBar = Cast<UUI_MonsterHPBar>(WidgetComponent->GetUserWidgetObject());
	if (tmpHPBar != nullptr)
	{
		UI_MonsterHPBar = tmpHPBar;
		UI_MonsterHPBar->SetOwnerActor(this);
	}
}

void AAllMonsterBase::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

UDataTable* AAllMonsterBase::GetMonsterDT()
{
	if (DT_MonsterInfo != nullptr) return DT_MonsterInfo;
	else return nullptr;
}

void AAllMonsterBase::SetState(EENEMY_STATE _Value)
{
	if (CurState == _Value) return;
	else CurState = _Value;
}

void AAllMonsterBase::SetTarget(AActor* _Value)
{
	if (_Value != nullptr)
	{
		Target = _Value;

		TargetLastLoc = Target->GetActorLocation();
	}
	else
	{
		Target = nullptr;
	}
}

void AAllMonsterBase::SetRangeAttackInterval(float _Value)
{
	if (_Value < 0.0f) _Value = 0.0f;

	RangeAttackInterval = _Value;
}

void AAllMonsterBase::SetMeleeAttackInterval(float _Value)
{
	if (_Value < 0.0f) _Value = 0.0f;

	MeleeAttackInterval = _Value;
}

void AAllMonsterBase::SetMoveSpeed(float _Value)
{
	if (_Value < 0.0f) _Value = 0.0f;

	
	if (GetMovementComponent() != nullptr)
	{
		MoveSpeed = _Value;
		GetCharacterMovement()->MaxWalkSpeed = MoveSpeed;
	}
}

void AAllMonsterBase::SetScore(int32 _Value)
{
	Score = _Value;
}

void AAllMonsterBase::CalculateCurHPWithDamage(const int _Damage, const FVector _AttackerLoc, const FVector _AttackerUpVector, const FVector _AttackerRightVector)
{
	Super::CalculateCurHPWithDamage(_Damage, _AttackerLoc, _AttackerUpVector, _AttackerRightVector);


	// 대미지 인디케이터 스폰(활성화)하고 대미지 수치 입력해주고 애니메이션 재생
	if (ObjectPoolSubsystem != nullptr)
	{
		ADamageIndicator* tmpIndicator = ObjectPoolSubsystem->GetDamageIndicator();
		if (IsValid(tmpIndicator))
		{
			FVector tmpLoc = GetActorLocation();
			tmpLoc = _AttackerLoc;

			tmpIndicator->GetRootComponent()->SetWorldLocation(tmpLoc);
			tmpIndicator->SetActive(true);
			tmpIndicator->SetDamageText(_Damage * (-1));
			tmpIndicator->PlayUIAnim_MoveText(EUMGSequencePlayMode::Forward);
		}

		if (IsValid(UI_MonsterHPBar))
		{
			UI_MonsterHPBar->UpdateHPBar(HPRatio);
		}
	}
}

void AAllMonsterBase::SetActive(const bool _Value)
{
	Super::SetActive(_Value);


	if (_Value == false)
	{
		//if (GEngine != nullptr) GEngine->AddOnScreenDebugMessage(-1, 2, FColor::Red, TEXT("AAllMonsterBase::SetActive(): SetActive False"));


		PrimaryActorTick.bCanEverTick = false;

		SetState(EENEMY_STATE::DEAD);
		GetRootComponent()->SetVisibility(false, true);

		// 인공지능 비활성화
		AAIController* tmpAIController = Cast<AAIController>(GetController());
		if (tmpAIController != nullptr)
		{
			//GEngine->AddOnScreenDebugMessage(-1, 2, FColor::Red, TEXT("AAllMonsterBase::SetActive(): Stop AI"));
			tmpAIController->GetBrainComponent()->StopLogic("");
			tmpAIController->GetBrainComponent()->GetBlackboardComponent()->SetValueAsObject("Target", nullptr);
			SetTarget(nullptr);
		}

		IsUseMonsterHPBar(false);

		GetMesh()->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		GetCharacterMovement()->GravityScale = 0;
		SetActorLocation(FVector(0.0f, 0.0f, 0.0f));


		// 몬스터 스포너에 의해서 스폰된 경우, 몬스터 스포너에게 스폰된 몬스터들 생존 여부를 확인시킴
		if (MonsterSpawner != nullptr)
		{
			MonsterSpawner->CheckAllMonstersDead();
		}
	}
	else if(_Value == true)
	{
		//if (GEngine != nullptr) GEngine->AddOnScreenDebugMessage(-1, 2, FColor::Red, TEXT("AAllMonsterBase::SetActive(): SetActive True"));


		PrimaryActorTick.bCanEverTick = true;

		SetState(EENEMY_STATE::IDLE);
		GetRootComponent()->SetVisibility(true, true);

		// 인공지능 재활성화 (초기화됨)
		AAIController* tmpAIController = Cast<AAIController>(GetController());
		if (tmpAIController != nullptr)
		{
			//GEngine->AddOnScreenDebugMessage(-1, 2, FColor::Red, TEXT("AAllMonsterBase::SetActive(): Restart AI"));
			tmpAIController->GetBrainComponent()->RestartLogic();
		}

		IsUseMonsterHPBar(true);

		GetMesh()->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
		GetCharacterMovement()->GravityScale = 1;
	}
}

void AAllMonsterBase::Dead(const FVector _AttackerLocation, bool _IsRandomPlayDeathAnim)
{
	Super::Dead(_AttackerLocation, _IsRandomPlayDeathAnim);


	GetMesh()->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	// SetActorEnableCollision(false);

	SetState(EENEMY_STATE::DEAD);

	if (AnimInst != nullptr)
	{
		AnimInst->StopAllMontages(0.25);
	}

	// 점수 액터 여기로 옮기기
	if (IsValid(ObjectPoolSubsystem))
	{
		AMonsterDropScoreActor* tmpScoreActor = ObjectPoolSubsystem->GetMonsterDropScoreActor();
		if (IsValid(tmpScoreActor))
		{
			tmpScoreActor->SetActorLocation(GetActorLocation());
			tmpScoreActor->SetActive(true, FName("EnemyAOEAttack"), FName("EnemyAOEAttack"));
			tmpScoreActor->SetScore(Score);
		}
	}

	// 인공지능 비활성화
	AAIController* tmpAIController = Cast<AAIController>(GetController());
	if (tmpAIController != nullptr)
	{
		//GEngine->AddOnScreenDebugMessage(-1, 1, FColor::Red, TEXT("AllMonsterBase::Dead(FVector): AI"));
		tmpAIController->GetBrainComponent()->StopLogic("");
	}

	// 포커스 풀기, 모션워핑 정보 지우기
	if (tmpAIController != nullptr)
	{
		tmpAIController->ClearFocus(EAIFocusPriority::Default);
		MotionWarpingComponent->RemoveWarpTarget("WarpTarget");
	}

	PlayDeathAnimation(_AttackerLocation, _IsRandomPlayDeathAnim);

	// 탄환 스폰 모두 정지
	if (BulletSpawner != nullptr)
	{
		BulletSpawner->StopAllTimerHandler();
	}
}

void AAllMonsterBase::PlayDeathAnimation(const FVector _AttackerLocation, bool _IsRandomPlayDeathAnim)
{
	// DT가 없으면 return;
	if (DT_MonsterInfo == nullptr) return;

	// DT에 죽음 애니메이션이 없으면 return;
	FSTR_MonsterInfo* tmpMonsterInfo;
	tmpMonsterInfo = DT_MonsterInfo->FindRow<FSTR_MonsterInfo>(MonsterName, FString(""));
	if (tmpMonsterInfo->arr_DeathAnimMontages_WithDirection.Num() <= 0) return;


	if (_IsRandomPlayDeathAnim == true)
	{
		int tmpMax = tmpMonsterInfo->arr_DeathAnimMontages_WithDirection.Num();
		if (tmpMax == 0) return;

		int tmpRandomInt = FMath::RandRange(0, tmpMax - 1);
		MyPlayAnimMontage(tmpMonsterInfo->arr_DeathAnimMontages_WithDirection[tmpRandomInt].AnimMontage, 1.0f);
	}
	else
	{
		float tmpAngle = MyMath::GetRelativeAngleFromTarget(GetActorLocation(), GetActorForwardVector(), _AttackerLocation, false);

		// 정면
		if ((tmpAngle >= 0.0f && tmpAngle < 45.0f) || (tmpAngle <= 0.0f && tmpAngle > -45.0f))
		{
			MyPlayAnimMontageByName("AM_Death_F", 1.0f);
		}
		// 오른쪽
		else if (tmpAngle >= 45.0f && tmpAngle < 135.0f)
		{
			MyPlayAnimMontageByName("AM_Death_R", 1.0f);
		}
		// 뒤
		else if ((tmpAngle >= 135.0f && tmpAngle <= 180.0f) || (tmpAngle >= -180.0f && tmpAngle <= -135.0f))
		{
			MyPlayAnimMontageByName("AM_Death_B", 1.0f);
		}
		// 왼쪽
		else if (tmpAngle > -135.0f && tmpAngle <= -45.0f)
		{
			MyPlayAnimMontageByName("AM_Death_L", 1.0f);
		}
	}
}

UAC_BulletSpawner* AAllMonsterBase::GetBulletSpawner()
{
	if (BulletSpawner != nullptr) return BulletSpawner;

	return nullptr;
}

float AAllMonsterBase::MyPlayAnimMontageByName(const FName _MontageName, const float _PlayRate)
{
	UAnimMontage* tmpMontage = AnimMontages.FindRef(_MontageName);
	if (tmpMontage == nullptr)
	{
		FString tmpstr = _MontageName.ToString();
		//if (GEngine != nullptr) GEngine->AddOnScreenDebugMessage(-1, 3, FColor::Red, FString::Printf(TEXT("AllMonsterBase::MyPlayAnimMontageByName, MontageName: %s is nullptr!"), *tmpstr));

		return -1.0f;
	}
	else
	{
		if (AnimInst != nullptr)
		{
			AnimInst->Montage_Play(tmpMontage, _PlayRate);
			return tmpMontage->GetPlayLength() / _PlayRate;
			//FString tmpstr = _MontageName.ToString();
			//GEngine->AddOnScreenDebugMessage(-1, 3, FColor::Red, FString::Printf(TEXT("AllMonsterBase::MyPlayAnimMontageByName, MontageName: %s Play Success!"), *tmpstr));
		}

		return -1.0f;
	}
}

float AAllMonsterBase::MyPlayAnimMontage(UAnimMontage* _Montage, const float _PlayRate)
{
	if (AnimInst != nullptr && _Montage != nullptr)
	{
		AnimInst->Montage_Play(_Montage, _PlayRate);

		return _Montage->GetPlayLength() / _PlayRate;
	}
	else
	{
		//if(GEngine != nullptr) GEngine->AddOnScreenDebugMessage(-1, 3, FColor::Red, FString::Printf(TEXT("AllMonsterBase::MyPlayAnimMontage Fail")));
		return -1.0f;
	}
}

void AAllMonsterBase::InitAllAnimMontages()
{
	if (DT_MonsterInfo != nullptr)
	{
		FSTR_MonsterInfo* tmpMonsterInfo;
		tmpMonsterInfo = DT_MonsterInfo->FindRow<FSTR_MonsterInfo>(MonsterName, FString(""));


		FName tmpName = FName("");
		UAnimMontage* tmpAnimMontage = nullptr;

		// 스폰 애니메이션들
		for (int i = 0; i < tmpMonsterInfo->arr_SpawnAnimMontages.Num(); i++)
		{
			tmpName = tmpMonsterInfo->arr_SpawnAnimMontages[i].AnimationName;
			tmpAnimMontage = tmpMonsterInfo->arr_SpawnAnimMontages[i].AnimMontage;

			AnimMontages.Add(tmpName, tmpAnimMontage);
		}

		// 피격 애니메이션들
		for (int i = 0; i < tmpMonsterInfo->arr_HitAnimMontages_WithDirection.Num(); i++)
		{
			tmpName = tmpMonsterInfo->arr_HitAnimMontages_WithDirection[i].AnimationName;
			tmpAnimMontage = tmpMonsterInfo->arr_HitAnimMontages_WithDirection[i].AnimMontage;

			AnimMontages.Add(tmpName, tmpAnimMontage);
		}

		// 죽음 애니메이션들
		for (int i = 0; i < tmpMonsterInfo->arr_DeathAnimMontages_WithDirection.Num(); i++)
		{
			tmpName = tmpMonsterInfo->arr_DeathAnimMontages_WithDirection[i].AnimationName;
			tmpAnimMontage = tmpMonsterInfo->arr_DeathAnimMontages_WithDirection[i].AnimMontage;

			AnimMontages.Add(tmpName, tmpAnimMontage);
		}

		// 기타 애니메이션들
		for (int i = 0; i < tmpMonsterInfo->arr_ETCAnimMontages.Num(); i++)
		{
			tmpName = tmpMonsterInfo->arr_ETCAnimMontages[i].AnimationName;
			tmpAnimMontage = tmpMonsterInfo->arr_ETCAnimMontages[i].AnimMontage;

			AnimMontages.Add(tmpName, tmpAnimMontage);
		}
	}
}

void AAllMonsterBase::SetMotionWarpingTarget(const AActor* _Target, FVector _Offset, bool _FollowTarget)
{
	Super::SetMotionWarpingTarget(_Target, _Offset, _FollowTarget);
}

void AAllMonsterBase::SetMotionWarpingLoc(const FVector _Location, FVector _Offset)
{
	Super::SetMotionWarpingLoc(_Location, _Offset);
}

void AAllMonsterBase::IsUseMonsterHPBar(bool _Value)
{
	if (UI_MonsterHPBar == nullptr)
	{
		//if(GEngine != nullptr) GEngine->AddOnScreenDebugMessage(-1, 3, FColor::Red, FString::Printf(TEXT("AllMonsterBase::IsUseMonsterHPBar: UI_MonsterHPBar Is Nullptr")));

		return;
	}

	if (_Value == true)
	{
		UI_MonsterHPBar->InitHPBar();
		UI_MonsterHPBar->SetVisibility(ESlateVisibility::HitTestInvisible);		
	}
	else if (_Value == false)
	{
		UI_MonsterHPBar->SetVisibility(ESlateVisibility::Collapsed);
	}
}

void AAllMonsterBase::SetMonsterSpawner(AActor* _MonsterSpanwer)
{
	if (IsValid(_MonsterSpanwer))
	{
		MonsterSpawner = Cast<AMonsterSpawner>(_MonsterSpanwer);
	}
	else
	{
		if (GEngine != nullptr)
		{
			//GEngine->AddOnScreenDebugMessage(-1, 3, FColor::Red, TEXT("AllMonsterBase::SetMonsterSpawner: Not Valid _MonsterSpawner"));
		}
	}
}

AActor* AAllMonsterBase::GetMonsterSpawner()
{
	if (IsValid(MonsterSpawner) == true) return MonsterSpawner;
	else return nullptr;
}