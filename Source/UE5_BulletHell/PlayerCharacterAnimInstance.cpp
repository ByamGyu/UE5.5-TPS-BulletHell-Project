#include "PlayerCharacterAnimInstance.h"
#include "Kismet/KismetMathLibrary.h" // Transform에 필요
#include "PlayerCharacter.h"
#include "AllWeaponBase.h"
#include "AllMonsterAnimInstanceBase.h"



UPlayerCharacterAnimInstance::UPlayerCharacterAnimInstance()
{
	Mouse_Yaw = 0.0f;
	Mouse_Pitch = 0.0f;
	CurSpeed = 0.0f;
	CurForwardMoveInputValue = 0;
	CurRightMoveInputValue = 0;
	IsFalling = false;
	CurState = EPLAYER_STATE::IDLE;
}

void UPlayerCharacterAnimInstance::NativeInitializeAnimation()
{
	APlayerCharacter* tmpCharacter = Cast<APlayerCharacter>(TryGetPawnOwner());
	if (tmpCharacter != nullptr) Owner = tmpCharacter;
	// else GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Red, TEXT("PlayerCharacterAnimInstance::NativeInitializeAnimation() Owner Is nullptr"));
}

void UPlayerCharacterAnimInstance::NativeUpdateAnimation(float DeltaSeconds)
{
	Super::NativeUpdateAnimation(DeltaSeconds);


	if (Owner != nullptr)
	{
		CurForwardMoveInputValue = Owner->GetCurForwardMoveInputValue();
		CurRightMoveInputValue = Owner->GetCurRightMoveInputValue();
		//GEngine->AddOnScreenDebugMessage(-1, 1, FColor::Red, "Y: " + FString::SanitizeFloat(CurForwardMoveInputValue));
		//GEngine->AddOnScreenDebugMessage(-1, 1, FColor::Red, "X: " + FString::SanitizeFloat(CurRightMoveInputValue));

		Mouse_Yaw = Owner->GetBaseAimRotation().Yaw;
		Mouse_Pitch = Owner->GetBaseAimRotation().Pitch;

		CurSpeed = Owner->GetVelocity().Length();
		if (CurSpeed > 0.0f)
		{
			CurMoveDirection = CalculMoveDirection();
		}

		//GEngine->AddOnScreenDebugMessage(-1, 1, FColor::Red, "Cur Speed: " + FString::SanitizeFloat(CurSpeed));

		IsFalling = Owner->GetMovementComponent()->IsFalling();

		CurState = Owner->GetState();
		//CurEquip = Owner->GetEquipState();
		CurVelocity = Owner->GetVelocity();

		// IK TEST
		// Tick마다 호출하는게 맞음
		if (Owner->GetWeapon() != nullptr)
		{
			IK_HandR_SocketTransform = Owner->GetWeapon()->GetMesh()->GetSocketTransform(FName("IK_HandR"));
			IK_HandL_SocketTransform = Owner->GetWeapon()->GetMesh()->GetSocketTransform(FName("IK_HandL"));			
		}
	}
}

float UPlayerCharacterAnimInstance::DotProductResult()
{
	// 앞뒤 판별
	// 결과는 스칼라
	// 결과가 0이면 직각, 양수면 정면, 음수면 뒤
	FVector ForwardVec = Owner->GetActorForwardVector();
	FVector tmpVelocity = Owner->GetVelocity().GetSafeNormal();
	tmpVelocity.Z = 0.0f; // 높낮이는 따지지 않음

	float Dot = FVector::DotProduct(ForwardVec, tmpVelocity);


	return Dot;
}

float UPlayerCharacterAnimInstance::DotProductResultDegree()
{
	// 앞뒤 판별
	// 결과는 스칼라
	// 결과가 0이면 직각, 양수면 정면, 음수면 뒤
	FVector ForwardVec = Owner->GetActorForwardVector();
	FVector tmpVelocity = Owner->GetVelocity().GetSafeNormal();
	tmpVelocity.Z = 0.0f; // 높낮이는 따지지 않음

	float Dot = FVector::DotProduct(ForwardVec, tmpVelocity);
	float AcosAngle = FMath::Acos(Dot);
	float AngleDegree = FMath::RadiansToDegrees(AcosAngle);


	return AngleDegree;
}

float UPlayerCharacterAnimInstance::CrossProductResult()
{
	// 좌우 판별
	// 결과는 벡터
	// 결과가 0이면 평행, 양수면 오른쪽, 음수면 왼쪽
	FVector UpVec = Owner->GetActorUpVector();
	FVector ForwardVec = Owner->GetActorForwardVector();
	FVector tmpVelocity = Owner->GetVelocity().GetSafeNormal();
	tmpVelocity.Z = 0.0f; // 높낮이는 따지지 않음

	FVector Cross = FVector::CrossProduct(ForwardVec, tmpVelocity).GetSafeNormal();


	return Cross.Z;
}

float UPlayerCharacterAnimInstance::CalculMoveDirection()
{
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

void UPlayerCharacterAnimInstance::AnimNotify_InitState()
{
	if (Owner != nullptr)
	{
		Owner->SetState(EPLAYER_STATE::IDLE);

		// 장비 보이기 설정
		Owner->SetShowWeapons(true, false);
	}
}
