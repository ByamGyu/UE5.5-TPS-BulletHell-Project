#include "AllMonsterAnimInstanceBase.h"

#include "GameFramework/Character.h"



UAllMonsterAnimInstanceBase::UAllMonsterAnimInstanceBase()
{
	CurSpeed = 0.0f;
	CurMoveDirection = 0.0f;
	CurState = EENEMY_STATE::IDLE;
}

void UAllMonsterAnimInstanceBase::NativeInitializeAnimation()
{
	Super::NativeInitializeAnimation();


	AAllMonsterBase* tmpCharacter = Cast<AAllMonsterBase>(TryGetPawnOwner());
	if (tmpCharacter != nullptr) Owner = tmpCharacter;
}

void UAllMonsterAnimInstanceBase::NativeUpdateAnimation(float DeltaSeconds)
{
	Super::NativeUpdateAnimation(DeltaSeconds);

	
	if (Owner != nullptr)
	{
		CurSpeed = Owner->GetVelocity().Length();
		CurState = Owner->GetState();

		// 현재 바라보는 방향 기준 움직이는 방향 알아내기
		if (CurSpeed > 0.0f)
		{
			CurMoveDirection = CalculMoveDirection();
			//if(GEngine != nullptr) GEngine->AddOnScreenDebugMessage(-1, DeltaSeconds, FColor::Red, FString::SanitizeFloat(CurMoveDirection));
		}
	}
	else
	{
		//if (GEngine != nullptr) GEngine->AddOnScreenDebugMessage(-1, DeltaSeconds, FColor::Red, TEXT("AllMonsterAnimInstanceBase::NativeUpdateAnimation(): Owner is nullptr!"));
	}
}

void UAllMonsterAnimInstanceBase::AnimNotify_InitState()
{
	if (Owner != nullptr)
	{
		Owner->SetState(EENEMY_STATE::IDLE);
	}
}

void UAllMonsterAnimInstanceBase::AnimNotify_TurnOnAuraEffect()
{
	if (Owner != nullptr)
	{
		//Owner->SetAuraEffect(true);
	}
}

void UAllMonsterAnimInstanceBase::AnimNotify_TurnOffAuraEffect()
{
	if (Owner != nullptr)
	{
		//Owner->SetAuraEffect(false);
	}
}

// 앞뒤 판별
// 결과는 스칼라
// 결과가 0이면 직각, 양수면 정면, 음수면 뒤
float UAllMonsterAnimInstanceBase::DotProductResult()
{
	if (Owner == nullptr) return -1e9;


	FVector ForwardVec = Owner->GetActorForwardVector();
	FVector tmpVelocity = Owner->GetVelocity().GetSafeNormal();
	tmpVelocity.Z = 0.0f; // 높낮이는 따지지 않음

	float Dot = FVector::DotProduct(ForwardVec, tmpVelocity);


	return Dot;
}

// 앞뒤 판별
// 결과는 스칼라
// 결과가 0이면 직각, 양수면 정면, 음수면 뒤
float UAllMonsterAnimInstanceBase::DotProductResultDegree()
{
	if (Owner == nullptr) return -1e9;


	FVector ForwardVec = Owner->GetActorForwardVector();
	FVector tmpVelocity = Owner->GetVelocity().GetSafeNormal();
	tmpVelocity.Z = 0.0f; // 높낮이는 따지지 않음

	float Dot = FVector::DotProduct(ForwardVec, tmpVelocity);
	float AcosAngle = FMath::Acos(Dot);
	float AngleDegree = FMath::RadiansToDegrees(AcosAngle);


	return AngleDegree;
}

// 좌우 판별
// 결과는 벡터
// 결과가 0이면 평행, 양수면 오른쪽, 음수면 왼쪽
float UAllMonsterAnimInstanceBase::CrossProductResult()
{
	if (Owner == nullptr) return -1e9;


	FVector UpVec = Owner->GetActorUpVector();
	FVector ForwardVec = Owner->GetActorForwardVector();
	FVector tmpVelocity = Owner->GetVelocity().GetSafeNormal();
	tmpVelocity.Z = 0.0f; // 높낮이는 따지지 않음

	FVector Cross = FVector::CrossProduct(ForwardVec, tmpVelocity).GetSafeNormal();

	return Cross.Z;
}

// 내적 외적 사용해서 정면 기준 어느 방향으로 이동 중인지 판별하기
float UAllMonsterAnimInstanceBase::CalculMoveDirection()
{
	if (Owner == nullptr) return -1e9;


	float tmpDot = DotProductResult();
	float tmpDotDegree = DotProductResultDegree();
	float tmpCross = CrossProductResult();

	// 앞방향
	if (tmpDot > 0)
	{
		// 오른쪽 방향
		if (tmpCross > 0)
		{
			CurMoveDirection = tmpDotDegree;
		}
		// 왼쪽 방향
		else
		{
			CurMoveDirection = -tmpDotDegree;
		}
	}
	// 뒷방향
	else
	{
		// 오른쪽 방향
		if (tmpCross > 0)
		{
			CurMoveDirection = tmpDotDegree;
		}
		// 왼쪽 방향
		else
		{
			CurMoveDirection = -tmpDotDegree;
		}
	}


	return CurMoveDirection;
}