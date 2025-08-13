#include "AllCharacterBase.h"
#include "PlayerCharacter.h"
#include "AllBulletBase.h"
#include "Kismet/KismetMathLibrary.h"
#include "MotionWarpingComponent.h"



AAllCharacterBase::AAllCharacterBase()
	: MaxHP(0),
	CurHP(MaxHP),
	HPRatio(1.0f),
	DefaultDamage(0.0f),
	Damage(DefaultDamage),
	DamageMultiply(1.0f),
	DefensiveRatio(1.0f),
	AttackSpeedRatio(1.0f)
{
	PrimaryActorTick.bCanEverTick = true;

	// 모든 캐릭터의 캡슐 콜리전은 지형과 캐릭터에만 영향을 받도록 한다.
	// 탄환과 관련된 콜리전은 피직스 콜리전을 사용함.
	GetCapsuleComponent()->SetCollisionProfileName(FName("WorldStaticOnly"));

	MotionWarpingComponent = CreateDefaultSubobject<UMotionWarpingComponent>(TEXT("MotionWarpingComponent"));

	// 오버레이 머티리얼
	static ConstructorHelpers::FObjectFinder<UMaterialInterface> tmpM(TEXT("/Game/MyFolder/MyVFX/OverlayEffects/CharacterMeshSurface/MI_CharacterMeshSurface"));
	if (tmpM.Succeeded())
	{
		M_Overlay = tmpM.Object;
	}

	DefaultMaxMovementSpeed = GetCharacterMovement()->MaxWalkSpeed;
}

void AAllCharacterBase::BeginPlay()
{
	Super::BeginPlay();
	

	if (M_Overlay != nullptr)
	{
		MI_Overlay = UMaterialInstanceDynamic::Create(M_Overlay, this);
	}
}

void AAllCharacterBase::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void AAllCharacterBase::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

}

void AAllCharacterBase::SetMaxHP(const int _Value)
{
	if (_Value < 0.0f) MaxHP = 0;
	else MaxHP = _Value;

	if (CurHP > MaxHP)
	{
		CurHP = MaxHP;
		HPRatio = 1.0f;
	}
	else
	{
		HPRatio = (float)CurHP / (float)MaxHP;
	}
}

void AAllCharacterBase::SetCurHP(const int _Value)
{
	if (_Value <= 0)
	{
		CurHP = 0;
		SetHPRatio(0.0f);
		Dead();
	}
	else
	{
		CurHP = _Value;

		float tmpHPRatio = (float)CurHP / (float)MaxHP;
		SetHPRatio(tmpHPRatio);
	}
}

void AAllCharacterBase::CalculateCurHPWithDamage(const int _Damage, const FVector _AttackerLoc, const FVector _AttackerUpVector, const FVector _AttackerRightVector)
{
	int tmpDamage = _Damage * DefensiveRatio;
	CurHP += tmpDamage;

	FVector2D InRange = FVector2D(0.0f, MaxHP);
	FVector2D OutRange = FVector2D(0.0f, 1.0f);
	float tmpHPRatio = FMath::GetMappedRangeValueClamped(InRange, OutRange, CurHP);

	if (tmpHPRatio <= 0.0f)
	{
		CurHP = 0;
		SetHPRatio(0.0f);
		Dead(_AttackerLoc);
	}
	else if (tmpHPRatio >= 1.0f)
	{
		CurHP = MaxHP;
		SetHPRatio(1.0f);
	}
	else
	{
		SetHPRatio(tmpHPRatio);
	}
}

void AAllCharacterBase::SetHPRatio(const float _Value)
{
	float tmpHPRatio = 0.0f;

	if (_Value < 0.0f) tmpHPRatio = 0.0f;
	else if (_Value > 1.0f) tmpHPRatio = 1.0f;
	else tmpHPRatio = _Value;

	HPRatio = tmpHPRatio;
}

void AAllCharacterBase::UpdateHPRatio()
{
	float tmpHPRatio = 0.0f;
	tmpHPRatio = (float)CurHP / (float)MaxHP;

	if (tmpHPRatio < 0.0f) tmpHPRatio = 0.0f;
	else if (tmpHPRatio > 1.0f) tmpHPRatio = 1.0f;

	HPRatio = tmpHPRatio;
}

void AAllCharacterBase::Dead(FVector _AttackerLocation, bool _IsRandomPlayDeathAnim)
{
	// 자식클래스에서 구현중
}

void AAllCharacterBase::SetDefaultDamage(const float _Value)
{
	if (_Value < 0.0f) DefaultDamage = 0.0f;
	else DefaultDamage = _Value;
}

void AAllCharacterBase::SetDamage(const float _Value)
{
	if (_Value < 0.0f) Damage = 0.0f;
	else Damage = _Value;
}

void AAllCharacterBase::SetDamageMultiply(float _Value)
{
	if (_Value < 0.0f) _Value = 0.0f;

	DamageMultiply = _Value;
}

void AAllCharacterBase::SetDefensiveRatio(const float _Value)
{
	if (_Value < 0.0f) DefensiveRatio = 0.0f;
	else if (_Value > 1.0f) DefensiveRatio = 1.0f;
	else DefensiveRatio = _Value;
}

void AAllCharacterBase::SetActive(const bool _Value)
{
	if (_Value == false)
	{
		PrimaryActorTick.bCanEverTick = false;

		CurHP = MaxHP;
		HPRatio = 1.0f;
		DefensiveRatio = 1.0f;
		IsActive = false;
	}
	else if (_Value == true)
	{
		PrimaryActorTick.bCanEverTick = false; // 나중에 바뀔수도? 혹은 캐릭터마다 오버라이드 해서 수정하기

		CurHP = MaxHP;
		HPRatio = 1.0f;
		DefensiveRatio = 1.0f;
		IsActive = true;
	}
}

void AAllCharacterBase::TimerHandleFunc_RunInvincibleDuringTime(float _InvincibleTime)
{
	if (GetWorld() == nullptr) return;


	SetInvincibleTime(_InvincibleTime);

	GetMesh()->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	GetWorld()->GetTimerManager().SetTimer(
		TimerHandle_ResetCollisions,
		this,
		&AAllCharacterBase::InvincibleDuringTime,
		InvincibleTime,
		false
	);
}

void AAllCharacterBase::InvincibleDuringTime()
{
	GetWorld()->GetTimerManager().ClearTimer(TimerHandle_InvincibleDuringTime);

	GetMesh()->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
}

void AAllCharacterBase::SetInvincibleTime(float _Value)
{
	if (_Value < 0.0f) _Value = 0.0f;

	InvincibleTime = _Value;
}

void AAllCharacterBase::SetMotionWarpingTarget(const AActor* _Target, FVector _Offset, bool _FollowTarget)
{
	if (MotionWarpingComponent != nullptr && IsValid(_Target))
	{
		// 기존 정보 삭제
		MotionWarpingComponent->RemoveWarpTarget("WarpTarget");

		MotionWarpingComponent->AddOrUpdateWarpTargetFromComponent(
			"WarpTarget", 
			_Target->GetRootComponent(),
			NAME_None,
			_FollowTarget,
			_Offset
			);
	}
}

void AAllCharacterBase::SetMotionWarpingLoc(const FVector _Location, FVector _Offset)
{
	if (MotionWarpingComponent != nullptr)
	{
		// 기존 모션워프 정보 삭제
		MotionWarpingComponent->RemoveWarpTarget("WarpTarget");

		MotionWarpingComponent->AddOrUpdateWarpTargetFromLocation(
			"WarpTarget",
			_Location + _Offset
		);
	}
}

void AAllCharacterBase::SetTimerHandleVarResetAfterTime(float _Value)
{
	if (_Value < 0.0f) _Value = 0.0f;


	TimerHandleVar_ResetAfterTime = _Value;
}

void AAllCharacterBase::TimerHandleFunc_RunResetCollisionOptions()
{
	if (GetWorld() == nullptr) return;

	GetWorld()->GetTimerManager().SetTimer(
		TimerHandle_ResetCollisions,
		this,
		&AAllCharacterBase::ResetCollisionOptions,
		TimerHandleVar_ResetAfterTime,
		false
	);
}

void AAllCharacterBase::ResetCollisionOptions()
{
	if (GetWorld() == nullptr) return;


	GetWorld()->GetTimerManager().ClearTimer(TimerHandle_ResetCollisions);


	if (TimerHandleVar_IsEnableCollision == false)
	{
		GetCapsuleComponent()->SetEnableGravity(TimerHandleVar_IsEnableGravity);
		GetCapsuleComponent()->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
		GetMesh()->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	}
	else if (TimerHandleVar_IsEnableCollision == true)
	{
		GetCapsuleComponent()->SetEnableGravity(TimerHandleVar_IsEnableGravity);
	}
}

void AAllCharacterBase::ActiveDamagedOverlayMaterial()
{
	ActiveDamagedOverlayMaterial_BPCall();
}

void AAllCharacterBase::ApplyBuffData(EBUFFTYPE _BuffType, float _BuffValue)
{
	EBUFFTYPE tmpBuffType = _BuffType;
	float tmpBuffValue = _BuffValue;


	if (tmpBuffType == EBUFFTYPE::NONE || tmpBuffType == EBUFFTYPE::END) return;


	if (tmpBuffType == EBUFFTYPE::DAMAGERATIO)
	{
		DamageMultiply += tmpBuffValue;
	}
	else if (tmpBuffType == EBUFFTYPE::DEFENSERATIO)
	{
		DefensiveRatio += (tmpBuffValue) * (-1);
	}
	else if (tmpBuffType == EBUFFTYPE::MOVEMENTSPEED)
	{
		float tmpAddValue = DefaultMaxMovementSpeed * tmpBuffValue;
		GetCharacterMovement()->MaxWalkSpeed += tmpAddValue;
	}
	else if (tmpBuffType == EBUFFTYPE::ATTACKSPEEDRATIO)
	{
		AttackSpeedRatio += tmpBuffValue;
	}
}
