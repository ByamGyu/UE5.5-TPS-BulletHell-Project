#pragma once

#include "CoreMinimal.h"
#include "Engine.h"
#include "GameFramework/Actor.h"



namespace MyMath
{
	inline bool IsTargetToMyFront(const FVector& _SelfLocation, const FVector& _SelfForwardVector, const FVector& _AttackerLocation, bool _IsPrintDebug)
	{
		FVector OwnerForward = _SelfForwardVector;
		OwnerForward.Z = 0.0f;
		OwnerForward.Normalize();

		FVector DirToAttacker = _AttackerLocation - _SelfLocation;
		DirToAttacker.Z = 0.0f;
		DirToAttacker.Normalize();

		float Dot = FVector::DotProduct(OwnerForward, DirToAttacker);

		if (_IsPrintDebug == true)
		{
			if (GEngine != nullptr)
			{
				GEngine->AddOnScreenDebugMessage(-1,
					2,
					FColor::Red,
					FString::Printf(TEXT("MyMaths::IsTargetToMyFront: IsTargetToMyFront: %s"), (Dot > 0.0f) ? TEXT("true") : TEXT("false")));
			}
		}


		return Dot > 0.0f;
	}

	inline bool IsTargetToMyRight(const FVector& _SelfLocation, const FVector& _SelfForwardVector, const FVector& _AttackerLocation, bool _IsPrintDebug)
	{
		FVector OwnerForward = _SelfForwardVector;
		OwnerForward.Z = 0.0f;
		OwnerForward.Normalize();

		FVector DirToAttacker = _AttackerLocation - _SelfLocation;
		DirToAttacker.Z = 0.0f;
		DirToAttacker.Normalize();

		float CrossZ = FVector::CrossProduct(OwnerForward, DirToAttacker).Z;

		if (_IsPrintDebug == true)
		{
			if (GEngine != nullptr)
			{
				GEngine->AddOnScreenDebugMessage(-1,
					2,
					FColor::Red,
					FString::Printf(TEXT("MyMaths::IsTargetToMyFront: %s"), (CrossZ < 0.0f) ? TEXT("true") : TEXT("false")));

			}
		}


		return CrossZ < 0.0f; // Z < 0이면 오른쪽
	}

	inline float GetRelativeAngleFromTarget(const FVector& _SelfLocation, const FVector& _SelfForwardVector, const FVector& _AttackerLocation, bool _IsPrintDebug)
	{
		//2D 평면에서만 계산
		FVector OwnerForward = _SelfForwardVector;
		OwnerForward.Z = 0.0f;
		OwnerForward.Normalize();

		FVector DirToAttaker = _AttackerLocation - _SelfLocation;
		DirToAttaker.Z = 0.0f;
		DirToAttaker.Normalize();

		// 내적을 통해 각도 구하기
		float DotResult = FVector::DotProduct(OwnerForward, DirToAttaker);
		DotResult = FMath::Clamp(DotResult, -1.0f, 1.0f);
		float AngleRadian = FMath::Acos(DotResult);
		float AngleDegree = FMath::RadiansToDegrees(AngleRadian);

		// 외적으로 오른쪽 왼쪽 판별
		float CrossResult = FVector::CrossProduct(OwnerForward, DirToAttaker).Z;
		if (CrossResult < 0)
		{
			AngleDegree *= -1.0f;
		}

		if (_IsPrintDebug == true)
		{
			if (GEngine != nullptr)
			{
				GEngine->AddOnScreenDebugMessage(-1, 
					2, 
					FColor::Red, 
					TEXT("MyMaths::GetRelativeAngleFromTarget: AngleDegree: ") + FString::SanitizeFloat(AngleDegree));
			}
		}


		return AngleDegree;
	}


	// 단순 탄퍼짐 적용하기
	inline float GetAdjustedDispersion(const float& _Dispersion)
	{
		float tmpDispersion = FMath::FRandRange(-_Dispersion, _Dispersion);

		return tmpDispersion;
	}

	// 탄 퍼짐에 정규분포 적용하기
	// 매개변수 Dir: 방향 벡터, 매개변수 ConeHalfAngleRad: 퍼지는 각도, 매개변수 Exponent: 탄포집도
	inline FVector VRandConeNormalDistribution(const FVector& _Dir, const float _ConeHalfAngleRad, const float _Exponent)
	{
		if (_ConeHalfAngleRad > 0.f)
		{
			const float ConeHalfAngleDegrees = FMath::RadiansToDegrees(_ConeHalfAngleRad);

			// 원뿔을 두 회전의 연결로 간주하십시오. 하나는 중앙선에서 "멀리" 있고 다른 하나는 원 "주변"에 있습니다.
			// 중심에서 멀어지는 회전에 지수를 적용합니다. 지수가 클수록 중심 주위에 점이 더 밀집되어 있습니다.
			const float FromCenter = FMath::Pow(FMath::FRand(), _Exponent);
			const float AngleFromCenter = FromCenter * ConeHalfAngleDegrees;
			const float AngleAround = FMath::FRand() * 360.0f;

			FRotator Rot = _Dir.Rotation();
			FQuat DirQuat(Rot);
			FQuat FromCenterQuat(FRotator(0.0f, AngleFromCenter, 0.0f));
			FQuat AroundQuat(FRotator(0.0f, 0.0, AngleAround));
			FQuat FinalDirectionQuat = DirQuat * AroundQuat * FromCenterQuat;
			FinalDirectionQuat.Normalize();

			return FinalDirectionQuat.RotateVector(FVector::ForwardVector);
		}
		else
		{
			return _Dir.GetSafeNormal();
		}
	}

	inline FQuat CalculVectorRotationQuaternion(FVector _VectorToRotate, FVector _TargetDirection, float _RollDegree = 0.0f)
	{
		FQuat QuatRotation;


		_VectorToRotate = _VectorToRotate.GetSafeNormal();
		// Pitch, Roll 값 제거
		FRotator TargetRotator = _TargetDirection.Rotation();
		TargetRotator.Pitch = 0.0f;
		TargetRotator.Roll = 0.0f;
		_TargetDirection = TargetRotator.Vector();

		float Dot = FVector::DotProduct(_VectorToRotate, _TargetDirection);

		if (FMath::IsNearlyEqual(Dot, -1.0f, KINDA_SMALL_NUMBER))
		{
			QuatRotation = FQuat(FVector::UpVector, PI);
		}
		else if (FMath::IsNearlyEqual(Dot, 1.0f, KINDA_SMALL_NUMBER))
		{
			QuatRotation = FQuat::Identity;
		}
		else
		{
			FVector Cross = FVector::CrossProduct(_VectorToRotate, _TargetDirection);
			float AngleGap = FMath::Acos(FMath::Clamp(Dot, -1.0f, 1.0f));
			FVector RotationAxis = Cross.GetSafeNormal();

			QuatRotation = FQuat(RotationAxis, AngleGap);
		}

		if (_RollDegree != 0.0f)
		{
			float RollRadian = FMath::DegreesToRadians(_RollDegree);
			FVector LocalRight = FVector::CrossProduct(_TargetDirection, FVector::UpVector).GetSafeNormal();
			FQuat RollQuat = FQuat(LocalRight, RollRadian);

			QuatRotation = QuatRotation * RollQuat;
		}


		return QuatRotation;

		//// 벡터를 특정 벡터와의 차이 만큼 회전시키기
		//{
		//	// 내적과 외적
		//	float Dot = FVector::DotProduct(_VectorToRotate.GetSafeNormal(), _TargetDirection.GetSafeNormal());
		//	FVector Cross = FVector::CrossProduct(_VectorToRotate.GetSafeNormal(), _TargetDirection.GetSafeNormal());

		//	// 내적 결과를 이용하여 두 벡터 사이의 각도를 계산한다(라디안)
		//	float AngleGap = acosf(FMath::ClampAngle(Dot, -1.0f, 1.0f));
		//	// 회전축은 두 벡터의 외적으로부터 얻음
		//	FVector RotationAxis = Cross.GetSafeNormal();

		//	QuatRotation = FQuat(RotationAxis, AngleGap);
		//}

		//// 벡터의 Roll을 오른쪽 방향으로 회전시키기(ex. 십자 모양을 X자로)
		//{
		//	if (RollDegree != 0.0f)
		//	{
		//		// 각도를 라디안으로 변환
		//		float RollRadian = FMath::DegreesToRadians(RollDegree);
		//		// 회전 축 설정
		//		FVector RotationAxis = FVector(1, 0, 0);
		//		// Roll 회전을 위한 쿼터니언 생성
		//		FQuat tmpQuat = FQuat(RotationAxis, RollRadian);

		//		// 쿼터니언 합성(곱연산)
		//		QuatRotation = QuatRotation * tmpQuat;
		//	}
		//}


		//return QuatRotation;
	}
}