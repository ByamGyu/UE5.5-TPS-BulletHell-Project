#include "AC_BulletSpawner.h"

#include "ObjectPoolSubsystem.h"
#include "Math/UnrealMathUtility.h"

#include "GameFramework/ProjectileMovementComponent.h"

#include "MyMaths.h"

#include "AllCharacterBase.h"
#include "AllMonsterBase.h"
#include "AllBulletBase.h"
#include "Bullet_Test.h"
#include "Bullet_Rifle.h"
#include "Bullet_Boss.h"
#include "Bullet_Enemy_AOERing.h"
#include "Bullet_Enemy_Range1.h"

#include "AIC_Base.h"
#include "BehaviorTree/BehaviorTree.h"
#include "BehaviorTree/BlackboardData.h"
#include "BehaviorTree/BlackboardComponent.h"



UAC_BulletSpawner::UAC_BulletSpawner()
{
	PrimaryComponentTick.bCanEverTick = false;

	Owner = nullptr;


	// DT 데이터 적용은 BeginPlay()에서 하는 것을 권장함
	static ConstructorHelpers::FObjectFinder<UDataTable> DT_BulletData(TEXT("DataTable'/Game/MyFolder/DataTables/DT_BulletInfo.DT_BulletInfo'"));
	if (DT_BulletData.Succeeded()) DT_BulletInfo = DT_BulletData.Object;


	// 딜레이를 이용한 원형 낙하 탄막 변수 디폴트 값
	CircleIntervalDropPattern_TimeInterval = 0.002f; // 노티파이 매개변수1
	CircleIntervalDropPattern_AngleStep = 17.0f; // 노티파이 매개변수2
	CircleIntervalDropPattern_GravityIntervalTime = 2.5f; // 노티파이 매개변수3
	CircleIntervalDropPattern_GravityIntervalAddTime = 0.15f; // 노티파이 매개변수4
	CircleIntervalDropPattern_CurBulletNums = 0;
	CircleIntervalDropPattern_MaxBulletNums = 315; // 노티파이 매개변수 5
	CircleIntervalDropPattern_StartLocationZ = 200.0f;
	CircleIntervalDropPattern_StartLocationFromCenter = 300.0f; // 노티파이 매개변수 6
	CircleIntervalDropPattern_LerpMoveTotalTime = 0.5f; // 노티파이 매개변수 7
	CircleIntervalDropPattern_BulletLifeTime = 10.0f; // 노티파이 매개변수 8
}

void UAC_BulletSpawner::BeginPlay()
{
	Super::BeginPlay();


	ObjectPoolSubsystem = GetWorld()->GetSubsystem<UObjectPoolSubsystem>();

	if (Cast<AAllCharacterBase>(GetOwner()) != nullptr)
	{
		Owner = Cast<AAllCharacterBase>(GetOwner());
	}
}

void UAC_BulletSpawner::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
}

UDataTable* UAC_BulletSpawner::GetBulletDT()
{
	if (DT_BulletInfo != nullptr) return DT_BulletInfo;
	else return nullptr;
}

const FSTR_BulletInfo& UAC_BulletSpawner::GetBulletDT_GetAllInfo(FName _RowName) const
{
	static FSTR_BulletInfo tmpInfo;


	if (DT_BulletInfo != nullptr)
	{
		static const FString ContextString(TEXT("Bullet Info Lookup"));
		if (const FSTR_BulletInfo* tmpBulletInfo_All = DT_BulletInfo->FindRow<FSTR_BulletInfo>(_RowName, ContextString))
		{
			return *tmpBulletInfo_All;
		}
		else
		{
			if (GEngine != nullptr)
			{
				GEngine->AddOnScreenDebugMessage(-1, 3.f, FColor::Red, TEXT("AC_BulletSpawner::GetBulletDT_GetAllInfo: Data Is Not Exist!"));
				return tmpInfo;
			}
			else return tmpInfo;
		}
	}
	else
	{
		GEngine->AddOnScreenDebugMessage(-1, 3.f, FColor::Red, TEXT("AC_BulletSpawner::GetBulletDT_GetAllInfo: Data Is Not Exist!"));
		return tmpInfo;
	}
}

void UAC_BulletSpawner::SetACOwner(AAllCharacterBase* _Value)
{
	if (IsValid(_Value))
	{
		Owner = _Value;
	}
}

void UAC_BulletSpawner::StopAllTimerHandler()
{
	if (Owner != nullptr)
	{
		Owner->GetWorldTimerManager().ClearTimer(CircleIntervalPattern_TimerHandle);
		Owner->GetWorldTimerManager().ClearTimer(CircleIntervalDropPattern_TimerHandle);
		Owner->GetWorldTimerManager().ClearTimer(HomingPattern_TimerHandle);
	}
}

bool UAC_BulletSpawner::CheckObjectPoolSubsystem()
{
	if (ObjectPoolSubsystem == nullptr)
	{
		ObjectPoolSubsystem = GetWorld()->GetSubsystem<UObjectPoolSubsystem>();
		if (ObjectPoolSubsystem == nullptr)
		{
			if (GEngine != nullptr)
			{
				//GEngine->AddOnScreenDebugMessage(-1, 3.f, FColor::Red, TEXT("AC_BulletSpawner::CheckObjectPoolSubsystem(): ObjectPool is nullptr!"));				
			}

			return false;
		}
	}

	return true;
}

bool UAC_BulletSpawner::CheckOwner()
{
	if (Owner == nullptr)
	{
		Owner = Cast<AAllCharacterBase>(GetOwner());
		if (Owner == nullptr)
		{
			if (GEngine != nullptr)
			{
				//GEngine->AddOnScreenDebugMessage(-1, 3.f, FColor::Red, TEXT("AC_BulletSpawner::CheckOwner(): Owner is nullptr!"));
				
			}

			return false;
		}
	}

	return true;
}

void UAC_BulletSpawner::RangeWeapon_Rifle_Fire(TSubclassOf<AAllBulletBase> _BulletClass, FVector _SpawnLoc, FVector _Dir, float _DamageMultiply, float _Dispersion, float _Exponent, bool _IsAiming)
{
	if (CheckObjectPoolSubsystem() == false) return;
	if (_BulletClass == nullptr)
	{
		// if (GEngine != nullptr) GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Red, TEXT("AC_BulletSpawner::RangeWeapon_Rifle_Fire(): Bullet Class Is Nullptr"));
		return;
	}


	if (ObjectPoolSubsystem->GetBulletByClass(_BulletClass) != nullptr)
	{
		AAllBulletBase* tmpBullet = ObjectPoolSubsystem->GetBulletByClass(_BulletClass);
		if (IsValid(tmpBullet))
		{
			FName tmpCollisionName = tmpBullet->GetCollisionName();
			float tmpLifeTime = tmpBullet->GetLifeTime();
			float tmpSpeed = tmpBullet->GetSpeed();
			float tmpDamage = tmpBullet->GetDamage() * _DamageMultiply;
			
			tmpBullet->GetRootComponent()->SetWorldLocation(_SpawnLoc);
			tmpBullet->SetActive(true, tmpCollisionName);
			tmpBullet->SetLifeTime(tmpLifeTime);
			tmpBullet->SetSpeed(tmpSpeed);
			tmpBullet->SetDamage(tmpDamage);


			// 조준 여부에 따라 분산도 차이 설정하기
			if (_IsAiming == true) _Dispersion = _Dispersion / 3;

			// 정규분포 분산도 적용
			FVector tmpDir = MyMath::VRandConeNormalDistribution(_Dir, _Dispersion, _Exponent);
			tmpBullet->FireInDirection(tmpDir);

			//if (GEngine != nullptr) GEngine->AddOnScreenDebugMessage(-1, 3.0f, FColor::Red, TEXT("AC_BulletSpawner::RangeWeapon_Rifle_Fire(): Bullet Name: ") + tmpBullet->GetName());
		}
		else
		{
			if (GEngine != nullptr) GEngine->AddOnScreenDebugMessage(-1, 3.0f, FColor::Red, TEXT("AC_BulletSpawner::RangeWeapon_Rifle_Fire(): Bullet is nullptr!"));
			return;
		}
	}
}

void UAC_BulletSpawner::RangeWeapon_Shotgun_Fire(TSubclassOf<AAllBulletBase> _BulletClass, int _NumofBullets, FVector _SpawnLoc, FVector _Dir, float _DamageMultiply, float _Dispersion, float _Exponent, bool _IsAiming)
{
	if (CheckObjectPoolSubsystem() == false) return;
	if (_BulletClass == nullptr)
	{
		if (GEngine != nullptr) GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Red, TEXT("AC_BulletSpawner::RangeWeapon_Shotgun_Fire(): Bullet Class Is Nullptr"));
		return;
	}

	
	for (int i = 0; i < _NumofBullets; i++)
	{
		if (ObjectPoolSubsystem->GetBulletByClass(_BulletClass) != nullptr)
		{
			AAllBulletBase* tmpBullet = ObjectPoolSubsystem->GetBulletByClass(_BulletClass);
			if (IsValid(tmpBullet))
			{
				FName tmpCollisionName = tmpBullet->GetCollisionName();
				float tmpLifeTime = tmpBullet->GetLifeTime();
				float tmpSpeed = tmpBullet->GetSpeed();
				float tmpDamage = tmpBullet->GetDamage() * _DamageMultiply;


				tmpBullet->GetRootComponent()->SetWorldLocation(_SpawnLoc);
				tmpBullet->SetActive(true, tmpCollisionName);
				tmpBullet->SetLifeTime(tmpLifeTime);
				tmpBullet->SetSpeed(tmpSpeed);
				tmpBullet->SetDamage(tmpDamage);


				// 조준 여부에 따라 분산도 차이 설정하기
				if (_IsAiming == true) _Dispersion = _Dispersion * 0.75f;

				// 정규분포 분산도 적용
				FVector tmpDir = MyMath::VRandConeNormalDistribution(_Dir, _Dispersion, _Exponent);
				tmpBullet->FireInDirection(tmpDir);
			}
			else
			{
				if (GEngine != nullptr) GEngine->AddOnScreenDebugMessage(-1, 3.0f, FColor::Red, TEXT("AC_BulletSpawner::RangeWeapon_Rifle_Fire(): Bullet is nullptr!"));
				return;
			}
		}
	}
}



void UAC_BulletSpawner::MonsterAttack_Turret1_FireSingle(TSubclassOf<AAllBulletBase> _BulletClass, FVector _SpawnLoc, FVector _Dir, float _BulletSpeed, int _BulletDamage, float _LifeTime)
{
	if (CheckObjectPoolSubsystem() == false ||
		Owner == nullptr
		) return;

	if (_BulletClass == nullptr)
	{
		if (GEngine != nullptr) GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Red, TEXT("AC_BulletSpawner::RangeWeapon_Rifle_Fire(): Bullet Class Is Nullptr"));
		return;
	}


	if (ObjectPoolSubsystem->GetBulletByClass(_BulletClass) != nullptr)
	{
		AAllBulletBase* tmpBullet = ObjectPoolSubsystem->GetBulletByClass(_BulletClass);
		if (IsValid(tmpBullet))
		{
			tmpBullet->GetRootComponent()->SetWorldLocation(_SpawnLoc);
			tmpBullet->SetActive(true, FName("EnemyAttack"));
			tmpBullet->SetLifeTime(_LifeTime);
			tmpBullet->SetSpeed(_BulletSpeed);
			tmpBullet->SetDamage(_BulletDamage);

			tmpBullet->FireInDirection(_Dir);
		}
		else
		{
			if (GEngine != nullptr) GEngine->AddOnScreenDebugMessage(-1, 3.0f, FColor::Red, TEXT("AC_BulletSpawner::MonsterAttack_Turret1_FireSingle(): Bullet is nullptr!"));
			return;
		}
	}
}

void UAC_BulletSpawner::MonsterAttack_NormalEnemy_SpiralPattern(TSubclassOf<AAllBulletBase> _BulletClass, int _BulletNums, float _BulletSpeed, bool _IsBulletTrailOn, float _BulletTrailLifeTime, float _BulletTrailWidth, float _DamageMultiply, float _LifeTime, float _RollDegree, FVector _LocationOffset, FVector _BulletScale, bool _IsTargetingToTarget, float _StartRadius, float _EndRadius, float _AngleMulitply, float _LineSpace, bool _CanDodge)
{
	if (CheckObjectPoolSubsystem() == false ||
		Owner == nullptr) return;


	// 사용 Tip
	// 1. StartRadius는 정면 벡터를 기준으로 계산됨. -45일 경우 왼쪽 45도 각도임
	// 2. AngleMulitply로 간격을 곱하여 넓힐 수 있음. 예를 들어 StartRadius와 EndRadius가 각각 -45, 45이고
	// AngleMulitply가 2일 경우, StartRadius와 EndRadius가 -90, 90인 효과를 가짐
	// 3. _LineSpace는 탄환이 원뿔 모양으로 발사된다 칠 때, 바닥면의 너비를 의미함.
	// 1.0보다 작아지면 바닥면의 너비가 좁아지고 (가장 멀리 스폰되는 탄환은 Owner로 부터 많이 가까움),
	// 1.0보다 커지면 바닥면의 너비가 커짐 (가장 멀리 스폰되는 탄환은 Owner로 부터 꽤 멀어짐)

	// 탄환 간격
	float RadiusStep = (_EndRadius - _StartRadius) / _BulletNums;

	FTransform OwnerTransform = Owner->GetActorTransform();
	FQuat OwnerQuat = OwnerTransform.GetRotation();
	float tmpRollRadian = FMath::DegreesToRadians(_RollDegree);
	FQuat tmpQuat = FQuat(FVector::ForwardVector, tmpRollRadian);
	tmpQuat = OwnerQuat * tmpQuat;

	float tmpDamage = Owner->GetDamage();
	if (tmpDamage <= 0.0f) tmpDamage = 1.0f;

	// 목표물에 락온하는 경우
	AActor* tmpPlayer = nullptr;
	FQuat ToTargetQuat = FQuat::Identity;
	FVector tmpToTarget = FVector::ZeroVector;
	if (_IsTargetingToTarget == true)
	{
		AAllMonsterBase* tmpMonster = Cast<AAllMonsterBase>(Owner);
		if (tmpMonster == nullptr) return;

		AAIC_Base* tmpAIC = Cast<AAIC_Base>(tmpMonster->GetController());
		if (tmpAIC == nullptr) return;

		tmpPlayer = Cast<AActor>(tmpAIC->GetBlackboardComponent()->GetValueAsObject(FName("Target")));
		if (tmpPlayer == nullptr) return;

		// 플레이어를 향하는 방향 벡터
		tmpToTarget = (tmpPlayer->GetActorLocation() - Owner->GetActorLocation()).GetSafeNormal();

		// Owner의 정면 벡터에서 플레이어를 향하는 벡터, 두 벡터의 각도 차이
		ToTargetQuat = FQuat::FindBetweenNormals(Owner->GetActorForwardVector(), tmpToTarget);
	}

	for (int i = 0; i < _BulletNums; i++)
	{
		// i번째 탄환의 시작위치로부터의 거리
		float Radius = _StartRadius + RadiusStep * i;
		// 최종 각도(탄환 간격의 크기가 AngleMulitply 만큼 배가 됨)
		float Angle = _AngleMulitply * Radius;

		FVector tmpDir = FVector(FMath::Cos(FMath::DegreesToRadians(Angle)), FMath::Sin(FMath::DegreesToRadians(Angle)), 0.0f);
		tmpDir = tmpQuat.RotateVector(tmpDir);

		if (_IsTargetingToTarget == true)
		{
			tmpDir = ToTargetQuat.RotateVector(tmpDir);
		}

		FVector StartLocation = Owner->GetActorLocation() + ((Radius * tmpDir) * _LineSpace);


		// 오브젝트 풀에서 탄환 가져오기
		AAllBulletBase* tmpBullet = ObjectPoolSubsystem->GetBulletByClass(_BulletClass);
		if (tmpBullet != nullptr)
		{
			tmpBullet->SetActorScale3D(_BulletScale);
			tmpBullet->GetRootComponent()->SetWorldLocation(StartLocation + _LocationOffset);
			tmpBullet->SetActive(true, FName("EnemyAttack"));
			tmpBullet->SetSpeed(_BulletSpeed);
			tmpBullet->SetLifeTime(_LifeTime);
			tmpBullet->SetDamage(tmpDamage * _DamageMultiply);
			tmpBullet->SetBulletTrailOnOff(_IsBulletTrailOn);
			tmpBullet->SetCanDodge(_CanDodge);

			tmpBullet->FireInDirection(tmpDir);
		}
	}
}

void UAC_BulletSpawner::FireAnyBulletClass(TSubclassOf<AAllBulletBase> _BulletClass, FVector _SpawnLoc, FVector _Dir, int _BulletDamage, float _LifeTime, FName _CollisionName)
{
	if (CheckObjectPoolSubsystem() == false ||
		Owner == nullptr
		) return;

	if (_BulletClass == nullptr)
	{
		if (GEngine != nullptr) GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Red, TEXT("AC_BulletSpawner::FireAnyBulletClass(): Bullet Class Is Nullptr"));
		return;
	}


	if (ObjectPoolSubsystem->GetBulletByClass(_BulletClass) != nullptr)
	{
		AAllBulletBase* tmpBullet = ObjectPoolSubsystem->GetBulletByClass(_BulletClass);
		if (IsValid(tmpBullet))
		{
			tmpBullet->GetRootComponent()->SetWorldLocation(_SpawnLoc);
			tmpBullet->SetActive(true, _CollisionName);
			tmpBullet->SetLifeTime(_LifeTime);
			tmpBullet->SetDamage(_BulletDamage);

			tmpBullet->FireInDirection(_Dir);
		}
		else
		{
			if (GEngine != nullptr) GEngine->AddOnScreenDebugMessage(-1, 3.0f, FColor::Red, TEXT("AC_BulletSpawner::MonsterAttack_Turret1_FireSingle(): Bullet is nullptr!"));
			return;
		}
	}
}

void UAC_BulletSpawner::FireArcAnyBulletClass(TSubclassOf<AAllBulletBase> _BulletClass, FVector _SpawnLoc, FVector _DestLoc, float _ArcParam, int _BulletDamage, float _LifeTime, FName _CollisionName, bool _IsDrawDebugLine)
{
	if (CheckObjectPoolSubsystem() == false ||
		Owner == nullptr) return;


	if (_BulletClass == nullptr)
	{
		if (GEngine != nullptr) GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Red, TEXT("AC_BulletSpawner::FireArcAnyBulletClass(): Bullet Class Is Nullptr"));
		return;
	}

	if (ObjectPoolSubsystem->GetBulletByClass(_BulletClass) != nullptr)
	{
		AAllBulletBase* tmpBullet = ObjectPoolSubsystem->GetBulletByClass(_BulletClass);
		if (IsValid(tmpBullet))
		{
			tmpBullet->GetRootComponent()->SetWorldLocation(_SpawnLoc);
			tmpBullet->SetActive(true, _CollisionName);
			tmpBullet->SetLifeTime(_LifeTime);
			tmpBullet->SetDamage(_BulletDamage);

			tmpBullet->HighAngleFire(_SpawnLoc, _DestLoc, _ArcParam, _IsDrawDebugLine);
		}
		else
		{
			if (GEngine != nullptr) GEngine->AddOnScreenDebugMessage(-1, 3.0f, FColor::Red, TEXT("AC_BulletSpawner::FireArcAnyBulletClass(): Bullet is nullptr!"));
			return;
		}
	}
}

void UAC_BulletSpawner::MonsterAttack_CirclePattern(int _BulletNums, float _BulletSpeed, FLinearColor _BulletColor, bool _IsBulletTrailOn, float _BulletTrailLifeTime, float _BulletTrailWidth, float _DamageMultiply, float _LifeTime, float _RollDegree, float _PitchDegree, FVector _LocationOffset, FVector _BulletScale, bool _IsTargetingToTarget, bool _CanDodge)
{
	if (CheckObjectPoolSubsystem() == false ||
		Owner == nullptr
		) return;


	float AngleStep = 360.0f / _BulletNums;

	FVector CurForwardVec = Owner->GetActorForwardVector();
	FVector CurRightVec = Owner->GetActorRightVector();
	float tmpRollRadian = FMath::DegreesToRadians(_RollDegree);
	float tmpPitchRadian = FMath::DegreesToRadians(_PitchDegree);
	FQuat QuatRotationRoll = FQuat(CurForwardVec, tmpRollRadian);
	FQuat QuatRotationPitch = FQuat(CurRightVec, tmpPitchRadian);
	FQuat QuatFinal = QuatRotationRoll * QuatRotationPitch;

	float tmpDamage = Owner->GetDamage();
	if (tmpDamage <= 0.0f) tmpDamage = 1.0f;

	// 목표물에 락온하는 경우
	AActor* tmpPlayer = nullptr;
	FQuat ToTargetQuat = FQuat::Identity;
	FVector tmpToTarget = FVector::ZeroVector;
	if (_IsTargetingToTarget == true)
	{
		AAllMonsterBase* tmpMonster = Cast<AAllMonsterBase>(Owner);
		if (tmpMonster == nullptr) return;

		AAIC_Base* tmpAIC = Cast<AAIC_Base>(tmpMonster->GetController());
		if (tmpAIC == nullptr) return;

		tmpPlayer = Cast<AActor>(tmpAIC->GetBlackboardComponent()->GetValueAsObject(FName("Target")));
		if (tmpPlayer == nullptr) return;

		// 플레이어를 향하는 방향 벡터
		tmpToTarget = (tmpPlayer->GetActorLocation() - Owner->GetActorLocation()).GetSafeNormal();

		// Owner의 정면 벡터에서 플레이어를 향하는 벡터, 두 벡터의 각도 차이
		ToTargetQuat = FQuat::FindBetweenNormals(Owner->GetActorForwardVector(), tmpToTarget);
	}

	// 탄환의 개수만큼 반복
	for (int i = 0; i < _BulletNums; i++)
	{
		float Angle = AngleStep * i; // 현재 각도
		FVector tmpDir = FVector(FMath::Cos(FMath::DegreesToRadians(Angle)), FMath::Sin(FMath::DegreesToRadians(Angle)), 0.0f);
		tmpDir = QuatFinal.RotateVector(tmpDir);
		
		if (_IsTargetingToTarget == true)
		{
			tmpDir = ToTargetQuat.RotateVector(tmpDir);
		}

		// 오브젝트 풀에서 탄환 가져오기
		ABullet_Boss* tmpBullet = ObjectPoolSubsystem->GetBulletBoss();
		if (tmpBullet != nullptr)
		{
			tmpBullet->SetActorScale3D(_BulletScale);
			tmpBullet->GetRootComponent()->SetWorldLocation(Owner->GetActorLocation() + _LocationOffset);
			tmpBullet->SetActive(true, FName("EnemyAttack"));
			tmpBullet->SetLifeTime(_LifeTime);
			tmpBullet->SetDamage((tmpDamage * _DamageMultiply));
			tmpBullet->SetSpeed(_BulletSpeed);
			tmpBullet->SetBulletTrailOnOff(_IsBulletTrailOn);
			tmpBullet->ChangeMeshColor(_BulletColor);
			tmpBullet->SetBulletTrailColor(_BulletColor);
			tmpBullet->SetCanDodge(_CanDodge);

			tmpBullet->FireInDirection(tmpDir);
		}
	}
}

void UAC_BulletSpawner::MonsterAttack_RandomCirclePattern(int _BulletNums, float _BulletSpeed, FLinearColor _BulletColor, bool _IsBulletTrailOn, float _BulletTrailLifeTime, float _BulletTrailWidth, float _DamageMultiply, float _LifeTime, float _RollDegree, FVector _LocationOffset, FVector _BulletScale, float _StartLocationFromCenterMin, float _StartLocationFromCenterMax, bool _IsTargetingToTarget, bool _CanDodge)
{
	if (CheckObjectPoolSubsystem() == false ||
		Owner == nullptr) return;

	FVector CurForwardVec = Owner->GetActorForwardVector();
	float tmpRollRadian = FMath::DegreesToRadians(_RollDegree);
	FQuat QuatRotation = FQuat(CurForwardVec, tmpRollRadian);

	float tmpDamage = Owner->GetDamage();
	if (tmpDamage <= 0.0f) tmpDamage = 1.0f;

	// 목표물에 락온하는 경우
	AActor* tmpPlayer = nullptr;
	FQuat ToTargetQuat = FQuat::Identity;
	FVector tmpToTarget = FVector::ZeroVector;
	if (_IsTargetingToTarget == true)
	{
		AAllMonsterBase* tmpMonster = Cast<AAllMonsterBase>(Owner);
		if (tmpMonster == nullptr) return;

		AAIC_Base* tmpAIC = Cast<AAIC_Base>(tmpMonster->GetController());
		if (tmpAIC == nullptr) return;

		tmpPlayer = Cast<AActor>(tmpAIC->GetBlackboardComponent()->GetValueAsObject(FName("Target")));
		if (tmpPlayer == nullptr) return;

		// 플레이어를 향하는 방향 벡터
		tmpToTarget = (tmpPlayer->GetActorLocation() - Owner->GetActorLocation()).GetSafeNormal();

		// Owner의 정면 벡터에서 플레이어를 향하는 벡터, 두 벡터의 각도 차이
		ToTargetQuat = FQuat::FindBetweenNormals(Owner->GetActorForwardVector(), tmpToTarget);
	}

	for (int i = 0; i < _BulletNums; i++)
	{
		float Radius = FMath::FRandRange(_StartLocationFromCenterMin, _StartLocationFromCenterMax);
		float Angle = FMath::FRandRange(0.0f, 360.0f);
		
		FVector tmpDir = FVector(FMath::Cos(FMath::DegreesToRadians(Angle)), FMath::Sin(FMath::DegreesToRadians(Angle)), 0.0f);
		tmpDir = QuatRotation.RotateVector(tmpDir);

		if (_IsTargetingToTarget == true)
		{
			tmpDir = ToTargetQuat.RotateVector(tmpDir);
		}

		FVector StartLocation = Owner->GetActorLocation() + Radius * tmpDir;
		
		// 오브젝트 풀에서 탄환 가져오기
		ABullet_Boss* tmpBullet = ObjectPoolSubsystem->GetBulletBoss();
		if (tmpBullet != nullptr)
		{
			tmpBullet->SetActorScale3D(_BulletScale);
			tmpBullet->GetRootComponent()->SetWorldLocation(StartLocation + _LocationOffset);
			tmpBullet->SetActive(true, FName("EnemyAttack"));
			tmpBullet->SetSpeed(_BulletSpeed);
			tmpBullet->SetLifeTime(_LifeTime);
			tmpBullet->SetDamage(tmpDamage * _DamageMultiply);
			tmpBullet->SetBulletTrailOnOff(_IsBulletTrailOn);
			tmpBullet->ChangeMeshColor(_BulletColor);
			tmpBullet->SetBulletTrailColor(_BulletColor);
			tmpBullet->SetCanDodge(_CanDodge);

			tmpBullet->FireInDirection(tmpDir);
		}
	}
}

void UAC_BulletSpawner::MonsterAttack_SpiralPattern(int _BulletNums, float _BulletSpeed, FLinearColor _BulletColor, bool _IsBulletTrailOn, float _BulletTrailLifeTime, float _BulletTrailWidth, float _DamageMultiply, float _LifeTime, float _RollDegree, FVector _LocationOffset, FVector _BulletScale, bool _IsTargetingToTarget, float _StartRadius, float _EndRadius, float _AngleMulitply, float _LineSpace, bool _CanDodge)
{
	if (CheckObjectPoolSubsystem() == false ||
		Owner == nullptr) return;


	// 사용 Tip
	// 1. StartRadius는 정면 벡터를 기준으로 계산됨. -45일 경우 왼쪽 45도 각도임
	// 2. AngleMulitply로 간격을 곱하여 넓힐 수 있음. 예를 들어 StartRadius와 EndRadius가 각각 -45, 45이고
	// AngleMulitply가 2일 경우, StartRadius와 EndRadius가 -90, 90인 효과를 가짐
	// 3. _LineSpace는 탄환이 원뿔 모양으로 발사된다 칠 때, 바닥면의 너비를 의미함.
	// 1.0보다 작아지면 바닥면의 너비가 좁아지고 (가장 멀리 스폰되는 탄환은 Owner로 부터 많이 가까움),
	// 1.0보다 커지면 바닥면의 너비가 커짐 (가장 멀리 스폰되는 탄환은 Owner로 부터 꽤 멀어짐)

	// 탄환 간격
	float RadiusStep = (_EndRadius - _StartRadius) / _BulletNums;

	FTransform OwnerTransform = Owner->GetActorTransform();
	FQuat OwnerQuat = OwnerTransform.GetRotation();
	float tmpRollRadian = FMath::DegreesToRadians(_RollDegree);
	FQuat tmpQuat = FQuat(FVector::ForwardVector, tmpRollRadian);
	tmpQuat = OwnerQuat * tmpQuat;

	float tmpDamage = Owner->GetDamage();
	if (tmpDamage <= 0.0f) tmpDamage = 1.0f;

	// 목표물에 락온하는 경우
	AActor* tmpPlayer = nullptr;
	FQuat ToTargetQuat = FQuat::Identity;
	FVector tmpToTarget = FVector::ZeroVector;
	if (_IsTargetingToTarget == true)
	{
		AAllMonsterBase* tmpMonster = Cast<AAllMonsterBase>(Owner);
		if (tmpMonster == nullptr) return;

		AAIC_Base* tmpAIC = Cast<AAIC_Base>(tmpMonster->GetController());
		if (tmpAIC == nullptr) return;

		tmpPlayer = Cast<AActor>(tmpAIC->GetBlackboardComponent()->GetValueAsObject(FName("Target")));
		if (tmpPlayer == nullptr) return;

		// 플레이어를 향하는 방향 벡터
		tmpToTarget = (tmpPlayer->GetActorLocation() - Owner->GetActorLocation()).GetSafeNormal();

		// Owner의 정면 벡터에서 플레이어를 향하는 벡터, 두 벡터의 각도 차이
		ToTargetQuat = FQuat::FindBetweenNormals(Owner->GetActorForwardVector(), tmpToTarget);
	}

	for (int i = 0; i < _BulletNums; i++)
	{
		// i번째 탄환의 시작위치로부터의 거리
		float Radius = _StartRadius + RadiusStep * i;
		// 최종 각도(탄환 간격의 크기가 AngleMulitply 만큼 배가 됨)
		float Angle = _AngleMulitply * Radius;

		FVector tmpDir = FVector(FMath::Cos(FMath::DegreesToRadians(Angle)), FMath::Sin(FMath::DegreesToRadians(Angle)), 0.0f);
		tmpDir = tmpQuat.RotateVector(tmpDir);

		if (_IsTargetingToTarget == true)
		{
			tmpDir = ToTargetQuat.RotateVector(tmpDir);
		}

		FVector StartLocation = Owner->GetActorLocation() + ((Radius * tmpDir) * _LineSpace);


		// 오브젝트 풀에서 탄환 가져오기
		ABullet_Boss* tmpBullet = ObjectPoolSubsystem->GetBulletBoss();
		if (tmpBullet != nullptr)
		{
			tmpBullet->SetActorScale3D(_BulletScale);
			tmpBullet->GetRootComponent()->SetWorldLocation(StartLocation + _LocationOffset);
			tmpBullet->SetActive(true, FName("EnemyAttack"));
			tmpBullet->SetSpeed(_BulletSpeed);
			tmpBullet->SetLifeTime(_LifeTime);
			tmpBullet->SetDamage(tmpDamage * _DamageMultiply);
			tmpBullet->SetBulletTrailOnOff(_IsBulletTrailOn);
			tmpBullet->ChangeMeshColor(_BulletColor);
			tmpBullet->SetBulletTrailColor(_BulletColor);
			tmpBullet->SetCanDodge(_CanDodge);

			tmpBullet->FireInDirection(tmpDir);
		}
	}
}

void UAC_BulletSpawner::MonsterAttack_RandomSpiralPattern(int _BulletNums, float _BulletSpeed, FLinearColor _BulletColor, bool _IsBulletTrailOn, float _BulletTrailLifeTime, float _BulletTrailWidth, float _DamageMultiply, float _LifeTime, float _RollDegree, FVector _LocationOffset, FVector _BulletScale, bool _IsTargetingToTarget, float _StartRadius, float _EndRadius, float _AngleMulitply, float _LineSpace, bool _CanDodge)
{
	if (CheckObjectPoolSubsystem() == false ||
		Owner == nullptr) return;


	// 사용 Tip
	// 1. StartRadius는 정면 벡터를 기준으로 계산됨. -45일 경우 왼쪽 45도 각도임
	// 2. AngleMulitply로 간격을 곱하여 넓힐 수 있음. 예를 들어 StartRadius와 EndRadius가 각각 -45, 45이고
	// AngleMulitply가 2일 경우, StartRadius와 EndRadius가 -90, 90인 효과를 가짐
	// 3. _LineSpace는 탄환이 원뿔 모양으로 발사된다 칠 때, 바닥면의 너비를 의미함.
	// 1.0보다 작아지면 바닥면의 너비가 좁아지고 (가장 멀리 스폰되는 탄환은 Owner로 부터 많이 가까움),
	// 1.0보다 커지면 바닥면의 너비가 커짐 (가장 멀리 스폰되는 탄환은 Owner로 부터 꽤 멀어짐)

	// 탄환 간격
	float RadiusStep = (_EndRadius - _StartRadius) / _BulletNums;

	FTransform OwnerTransform = Owner->GetActorTransform();
	FQuat OwnerQuat = OwnerTransform.GetRotation();
	float tmpRollRadian = FMath::DegreesToRadians(_RollDegree);
	FQuat tmpQuat = FQuat(FVector::ForwardVector, tmpRollRadian);
	tmpQuat = OwnerQuat * tmpQuat;

	float tmpDamage = Owner->GetDamage();
	if (tmpDamage <= 0.0f) tmpDamage = 1.0f;

	// 목표물에 락온하는 경우
	AActor* tmpPlayer = nullptr;
	FQuat ToTargetQuat = FQuat::Identity;
	FVector tmpToTarget = FVector::ZeroVector;
	if (_IsTargetingToTarget == true)
	{
		AAllMonsterBase* tmpMonster = Cast<AAllMonsterBase>(Owner);
		if (tmpMonster == nullptr) return;

		AAIC_Base* tmpAIC = Cast<AAIC_Base>(tmpMonster->GetController());
		if (tmpAIC == nullptr) return;

		tmpPlayer = Cast<AActor>(tmpAIC->GetBlackboardComponent()->GetValueAsObject(FName("Target")));
		if (tmpPlayer == nullptr) return;

		// 플레이어를 향하는 방향 벡터
		tmpToTarget = (tmpPlayer->GetActorLocation() - Owner->GetActorLocation()).GetSafeNormal();

		// Owner의 정면 벡터에서 플레이어를 향하는 벡터, 두 벡터의 각도 차이
		ToTargetQuat = FQuat::FindBetweenNormals(Owner->GetActorForwardVector(), tmpToTarget);
	}

	for (int i = 0; i < _BulletNums; i++)
	{
		float Radius = FMath::FRandRange(_StartRadius, _EndRadius);
		float Angle = Radius * _AngleMulitply;

		FVector tmpDir = FVector(FMath::Cos(FMath::DegreesToRadians(Angle)), FMath::Sin(FMath::DegreesToRadians(Angle)), 0.0f);
		tmpDir = tmpQuat.RotateVector(tmpDir);

		if (_IsTargetingToTarget == true)
		{
			tmpDir = ToTargetQuat.RotateVector(tmpDir);
		}

		FVector StartLocation = Owner->GetActorLocation() + ((Radius * tmpDir) * _LineSpace);


		// 오브젝트 풀에서 탄환 가져오기
		ABullet_Boss* tmpBullet = ObjectPoolSubsystem->GetBulletBoss();
		if (tmpBullet != nullptr)
		{
			tmpBullet->SetActorScale3D(_BulletScale);
			tmpBullet->GetRootComponent()->SetWorldLocation(StartLocation + _LocationOffset);
			tmpBullet->SetActive(true, FName("EnemyAttack"));
			tmpBullet->SetSpeed(_BulletSpeed);
			tmpBullet->SetLifeTime(_LifeTime);
			tmpBullet->SetDamage(tmpDamage * _DamageMultiply);
			tmpBullet->SetBulletTrailOnOff(_IsBulletTrailOn);
			tmpBullet->ChangeMeshColor(_BulletColor);
			tmpBullet->SetBulletTrailColor(_BulletColor);
			tmpBullet->SetCanDodge(_CanDodge);

			tmpBullet->FireInDirection(tmpDir);
		}
	}
}

void UAC_BulletSpawner::MonsterAttack_CrossPattern(int _BulletNums, float _BulletSpeed, FLinearColor _BulletColor, bool _IsBulletTrailOn, float _BulletTrailLifeTime, float _BulletTrailWidth, float _DamageMultiply, float _LifeTime, float _RollDegree, FVector _LocationOffset, float _LocationFromCenter, FVector _BulletScale, bool _TargettingToTarget, float _StartRadius, float _EndRadius, float _AngleMultiply, bool _CanDodge)
{
	// + 모양 탄막 패턴
	// 사용 Tip
	// 1. StartRadius는 정면 벡터를 기준으로 계산됨. -45일 경우 왼쪽 45도 각도임
	// 2. AngleMulitply로 간격을 곱하여 넓힐 수 있음. 예를 들어 StartRadius와 EndRadius가 각각 -45, 45이고
	// AngleMulitply가 2일 경우, StartRadius와 EndRadius가 -90, 90인 효과를 가짐

	if (CheckObjectPoolSubsystem() == false ||
		Owner == nullptr) return;
	

	// 무조건 확정인 것들1
	// 각도 차 및 현재 위치
	float RadiusStep = (_EndRadius - _StartRadius) / _BulletNums;
	FVector tmpCurLoc = Owner->GetActorLocation();

	// 좌우 발사에 맞게 계산하기
	// 쿼터니언 구해서 RollDegree 반영한 회전 쿼터니언 계산하기
	FTransform OwnerTransform = Owner->GetActorTransform();
	FQuat OwnerQuat = OwnerTransform.GetRotation();
	float tmpRollRadian = FMath::DegreesToRadians(_RollDegree);
	// 캐릭터 정면 벡터를 기준으로 해야 기준이 꼬이지 않음. (캐릭터의 정면은 불변)
	FQuat tmpQuat = FQuat(FVector::ForwardVector, tmpRollRadian);
	// 캐릭터의 현재 방향 + 쿼터니언 회전 방향
	tmpQuat = OwnerQuat * tmpQuat;

	// 무조건 확정인 것들2
	// 대미지 정보 가져오기
	float tmpDamage = Owner->GetDamage();
	if (tmpDamage <= 0.0f) tmpDamage = 1.0f;

	// 목표물에 락온하는 경우
	AActor* tmpPlayer = nullptr;
	FQuat ToTargetQuat = FQuat::Identity;
	FVector tmpToTarget = FVector::ZeroVector;
	if (_TargettingToTarget == true)
	{
		AAllMonsterBase* tmpMonster = Cast<AAllMonsterBase>(Owner);
		if (tmpMonster == nullptr) return;

		AAIC_Base* tmpAIC = Cast<AAIC_Base>(tmpMonster->GetController());
		if (tmpAIC == nullptr) return;

		tmpPlayer = Cast<AActor>(tmpAIC->GetBlackboardComponent()->GetValueAsObject(FName("Target")));
		if (tmpPlayer == nullptr) return;

		// 플레이어를 향하는 방향 벡터
		tmpToTarget = (tmpPlayer->GetActorLocation() - Owner->GetActorLocation()).GetSafeNormal();

		// Owner의 정면 벡터에서 플레이어를 향하는 벡터, 두 벡터의 각도 차이
		ToTargetQuat = FQuat::FindBetweenNormals(Owner->GetActorForwardVector(), tmpToTarget);
	}

	// 좌우 발사
	for (int i = 0; i < _BulletNums; i++)
	{
		float Radius = _StartRadius + RadiusStep * i;
		float Angle = _AngleMultiply * Radius;

		FVector tmpDir = FVector(FMath::Cos(FMath::DegreesToRadians(Angle)), FMath::Sin(FMath::DegreesToRadians(Angle)), 0.0f);
		tmpDir = tmpQuat.RotateVector(tmpDir);

		if (_TargettingToTarget == true)
		{
			tmpDir = ToTargetQuat.RotateVector(tmpDir);
		}

		ABullet_Boss* tmpBullet = ObjectPoolSubsystem->GetBulletBoss();
		if (tmpBullet != nullptr)
		{
			tmpBullet->SetActorScale3D(_BulletScale);
			tmpBullet->GetRootComponent()->SetWorldLocation(tmpCurLoc + _LocationOffset + (tmpDir * _LocationFromCenter));
			tmpBullet->SetActive(true, FName("EnemyAttack"));
			tmpBullet->SetSpeed(_BulletSpeed);
			tmpBullet->SetLifeTime(_LifeTime);
			tmpBullet->SetDamage(tmpDamage * _DamageMultiply);
			tmpBullet->SetBulletTrailOnOff(_IsBulletTrailOn);
			tmpBullet->ChangeMeshColor(_BulletColor);
			tmpBullet->SetBulletTrailColor(_BulletColor);
			tmpBullet->SetCanDodge(_CanDodge);

			tmpBullet->FireInDirection(tmpDir);
		}
	}

	// 상하 발사
	for (int i = 0; i < _BulletNums; i++)
	{
		// i번째 탄환의 시작위치로부터의 거리
		float Radius = _StartRadius + RadiusStep * i;
		// 최종 각도(탄환 간격의 크기가 AngleMultiply 만큼 배가 됨)
		float Angle = _AngleMultiply * Radius;
		// 현재 탄환을 기준으로 상하 호를 그리는 벡터 방향
		FVector tmpDir = FVector(FMath::Cos(FMath::DegreesToRadians(Angle)), 0.0f, FMath::Sin(FMath::DegreesToRadians(Angle)));
		tmpDir = tmpQuat.RotateVector(tmpDir);

		if (_TargettingToTarget == true)
		{
			tmpDir = ToTargetQuat.RotateVector(tmpDir);
		}

		// 오브젝트 풀에서 탄환 가져오기
		ABullet_Boss* tmpBullet = ObjectPoolSubsystem->GetBulletBoss();
		if (tmpBullet != nullptr)
		{
			tmpBullet->SetActorScale3D(_BulletScale);
			tmpBullet->GetRootComponent()->SetWorldLocation(tmpCurLoc + _LocationOffset + (tmpDir * _LocationFromCenter));
			tmpBullet->SetActive(true, FName("EnemyAttack"));
			tmpBullet->SetSpeed(_BulletSpeed);
			tmpBullet->SetLifeTime(_LifeTime);
			tmpBullet->SetDamage(tmpDamage * _DamageMultiply);
			tmpBullet->ChangeMeshColor(_BulletColor);
			tmpBullet->SetBulletTrailColor(_BulletColor);
			tmpBullet->SetCanDodge(_CanDodge);

			tmpBullet->FireInDirection(tmpDir);
		}
	}
}

void UAC_BulletSpawner::MonsterAttack_SetAndRunCircleIntervalPattern(int _BulletNums, float _BulletSpeed, FLinearColor _BulletColor, bool _IsBulletTrailOn, float _BulletTrailLifeTime, float _BulletTrailWidth, float _DamageMultiply, float _LifeTime, float _PitchDegree, FVector _LocationOffset, FVector _BulletScale, float _TimeInterval, float _AngleStep, float _StartLocationZ, float _StartLocationFromCenter, bool _CanDodge)
{
	if (CheckObjectPoolSubsystem() == false ||
		Owner == nullptr
		) return;


	// 옵션 설정
	CircleIntervalPattern_MaxBulletNums = _BulletNums;
	CircleIntervalPattern_BulletSpeed = _BulletSpeed;
	CircleIntervalPattern_BulletColor = _BulletColor;
	CircleIntervalPattern_IsBulletTrailOn = _IsBulletTrailOn;
	CircleIntervalPattern_BulletTrailLifeTime = _BulletTrailLifeTime;
	CircleIntervalPattern_BulletTrailWidth = _BulletTrailWidth;
	CircleIntervalPattern_DamageMultiply = _DamageMultiply;
	CircleIntervalPattern_BulletLifeTime = _LifeTime;
	CircleIntervalPattern_PitchDegree = _PitchDegree;
	CircleIntervalPattern_LocationOffset = _LocationOffset;
	CircleIntervalPattern_BulletScale = _BulletScale;
	CircleIntervalPattern_TimeInterval = _TimeInterval;
	CircleIntervalPattern_AngleStep = _AngleStep;
	CircleIntervalPattern_StartLocationZ = _StartLocationZ;
	CircleIntervalPattern_StartLocationFromCenter = _StartLocationFromCenter;	
	CircleIntervalPattern_CanDodge = _CanDodge;

	// 초기화
	CircleIntervalPattern_CurBulletNums = 0;

	
	Owner->GetWorldTimerManager().SetTimer(
		CircleIntervalPattern_TimerHandle,
		this,
		&UAC_BulletSpawner::CircleIntervalPattern,
		CircleIntervalPattern_TimeInterval,
		true
	);
}

void UAC_BulletSpawner::CircleIntervalPattern()
{
	if (CheckObjectPoolSubsystem() == false ||
		Owner == nullptr) return;


	// 진행도
	CircleIntervalPattern_CurBulletNums++;

	// 필요한 정보
	FVector tmpCurLoc = Owner->GetActorLocation();
	float tmpDamage = Owner->GetDamage();

	FVector CurRightVec = Owner->GetActorRightVector();
	float tmpPitchRadian = FMath::RadiansToDegrees(CircleIntervalPattern_PitchDegree);
	FQuat QuatRotationPitch = FQuat(CurRightVec, tmpPitchRadian);
	FQuat QuatFinal = QuatRotationPitch;


	if (CircleIntervalPattern_CurBulletNums == CircleIntervalPattern_MaxBulletNums)
	{
		CircleIntervalPattern_CurBulletNums = 0;
		Owner->GetWorldTimerManager().ClearTimer(CircleIntervalPattern_TimerHandle);
	}
	else
	{
		float Angle = CircleIntervalPattern_AngleStep * CircleIntervalPattern_CurBulletNums; // 현재 발사 방향
		FVector tmpDir = FVector(FMath::Cos(FMath::DegreesToRadians(Angle)), FMath::Sin(FMath::DegreesToRadians(Angle)), 0.0f);
		tmpDir = QuatFinal.RotateVector(tmpDir);

		// 오브젝트 풀에서 탄환 가져오기
		ABullet_Boss* tmpBullet = ObjectPoolSubsystem->GetBulletBoss();
		if (tmpBullet != nullptr)
		{
			tmpBullet->SetActorScale3D(CircleIntervalPattern_BulletScale);
			tmpBullet->GetRootComponent()->SetWorldLocation(tmpCurLoc + CircleIntervalPattern_LocationOffset);
			tmpBullet->SetActive(true, FName("EnemyAttack"));
			tmpBullet->SetBulletTrailOnOff(CircleIntervalPattern_IsBulletTrailOn); // SetActive 뒤에 실행되어야 함!
			tmpBullet->SetBulletTrailLifeTime(CircleIntervalPattern_BulletTrailLifeTime);
			tmpBullet->SetBulletTrailRibbonWidth(CircleIntervalPattern_BulletTrailWidth);
			tmpBullet->ChangeMeshColor(CircleIntervalPattern_BulletColor);
			tmpBullet->SetBulletTrailColor(CircleIntervalPattern_BulletColor);
			tmpBullet->SetSpeed(CircleIntervalPattern_BulletSpeed);
			tmpBullet->SetLifeTime(CircleIntervalPattern_BulletLifeTime);
			tmpBullet->SetDamage(tmpDamage * CircleIntervalPattern_DamageMultiply);			
			tmpBullet->SetCanDodge(CircleIntervalPattern_CanDodge);

			tmpBullet->FireInDirection(tmpDir);
		}
	}
}

void UAC_BulletSpawner::MonsterAttack_SetAndRunCircleIntervalDropPattern(int _BulletNums, FLinearColor _BulletColor, bool _IsBulletTrailOn, float _BulletTrailLifeTime, float _BulletTrailWidth, float _DamageMultiply, float _BulletLifeTime, FVector _LocationOffset, FVector _BulletScale, float _TimeInterval, float _AngleStep, float _StartLocationZ, float _StartLocationFromCenter, float _LineInterval, float _GravityIntervalTime, float _GravityIntervalAddTime, float _LerpMoveTotalTime, bool _CanDodge)
{
	if (CheckObjectPoolSubsystem() == false ||
		Owner == nullptr) return;


	// 옵션 설정
	CircleIntervalDropPattern_MaxBulletNums = _BulletNums;
	CircleIntervalDropPattern_BulletColor = _BulletColor;
	CircleIntervalDropPattern_IsBulletTrailOn = _IsBulletTrailOn;
	CircleIntervalDropPattern_BulletTrailLifeTime = _BulletTrailLifeTime;
	CircleIntervalDropPattern_BulletTrailWidth = _BulletTrailWidth;
	CircleIntervalDropPattern_DamageMultiply = _DamageMultiply;
	CircleIntervalDropPattern_BulletLifeTime = _BulletLifeTime;
	CircleIntervalDropPattern_LocationOffset = _LocationOffset;
	CircleIntervalDropPattern_BulletScale = _BulletScale;
	CircleIntervalDropPattern_TimeInterval = _TimeInterval;
	CircleIntervalDropPattern_AngleStep = _AngleStep;
	CircleIntervalDropPattern_StartLocationZ = _StartLocationZ;
	CircleIntervalDropPattern_StartLocationFromCenter = _StartLocationFromCenter;
	CircleIntervalDropPattern_LineInterval = _LineInterval;
	CircleIntervalDropPattern_GravityIntervalTime = _GravityIntervalTime;
	CircleIntervalDropPattern_GravityIntervalAddTime = _GravityIntervalAddTime;
	CircleIntervalDropPattern_LerpMoveTotalTime = _LerpMoveTotalTime;
	CircleIntervalDropPattern_CanDodge = _CanDodge;


	// 초기화
	CircleIntervalDropPattern_CurBulletNums = 0;


	Owner->GetWorldTimerManager().SetTimer(
		CircleIntervalDropPattern_TimerHandle,
		this,
		&UAC_BulletSpawner::CircleIntervalDropPattern,
		CircleIntervalDropPattern_TimeInterval,
		true
	);
}

void UAC_BulletSpawner::CircleIntervalDropPattern()
{
	if (CheckObjectPoolSubsystem() == false ||
		Owner == nullptr) return;


	// 진행도
	CircleIntervalDropPattern_CurBulletNums++;
	// 필요한 정보
	FVector tmpCurLoc = Owner->GetActorLocation();
	float tmpDamage = Owner->GetDamage();


	// 탄환 한 줄(원 둘레) 출력될 때 마다 중력 작동 시간 늘리기
	int tmp = 360 / CircleIntervalDropPattern_AngleStep;
	if (CircleIntervalDropPattern_CurBulletNums % tmp == 0)
	{
		CircleIntervalDropPattern_GravityIntervalTime += CircleIntervalDropPattern_GravityIntervalAddTime;
	}


	if (CircleIntervalDropPattern_CurBulletNums == CircleIntervalDropPattern_MaxBulletNums)
	{
		CircleIntervalDropPattern_CurBulletNums = 0;
		Owner->GetWorldTimerManager().ClearTimer(CircleIntervalDropPattern_TimerHandle);
	}
	else
	{
		float Angle = CircleIntervalDropPattern_AngleStep * CircleIntervalDropPattern_CurBulletNums; // 현재 발사 방향
		FVector tmpDir = FVector(FMath::Cos(FMath::DegreesToRadians(Angle)), FMath::Sin(FMath::DegreesToRadians(Angle)), 0.0f);


		// 오브젝트 풀에서 탄환 가져오기
		ABullet_Boss* tmpBullet = ObjectPoolSubsystem->GetBulletBoss();
		if (tmpBullet != nullptr)
		{
			FVector StartLoc = tmpCurLoc + CircleIntervalDropPattern_LocationOffset;
			// (tmpDir * 300.0f) 중심으로부터의 거리
			// (tmpDir * CircleIntervalDropPattern_CurBulletNums * 5.0f) 탄환 별 퍼져나가는 거리
			FVector tmpLoc = StartLoc + (tmpDir * CircleIntervalDropPattern_StartLocationFromCenter) + (tmpDir * CircleIntervalDropPattern_CurBulletNums * CircleIntervalDropPattern_LineInterval);
			
			tmpBullet->GetRootComponent()->SetWorldLocation(StartLoc);
			tmpBullet->SetActive(true, FName("EnemyAttack")); // SetActive가 SetActorLocation 직후에 실행되야 함(이펙트 늘어짐 문제 발생 때문)
			tmpBullet->SetBulletTrailOnOff(CircleIntervalDropPattern_IsBulletTrailOn); // SetActive 뒤에 실행되어야 함!
			tmpBullet->ChangeMeshColor(CircleIntervalDropPattern_BulletColor);
			tmpBullet->SetBulletTrailColor(CircleIntervalDropPattern_BulletColor);
			tmpBullet->SetBulletTrailLifeTime(CircleIntervalDropPattern_BulletTrailLifeTime);
			tmpBullet->SetBulletTrailRibbonWidth(CircleIntervalDropPattern_BulletTrailWidth);
			tmpBullet->SetLifeTime(CircleIntervalDropPattern_BulletLifeTime);
			tmpBullet->SetDamage(tmpDamage * CircleIntervalDropPattern_DamageMultiply);
			tmpBullet->SetMoveToLocLerp(StartLoc, tmpLoc, CircleIntervalDropPattern_LerpMoveTotalTime, 75, 0.0f, true);
			tmpBullet->LerpMove_SetGravityActiveTimeLatency(CircleIntervalDropPattern_GravityIntervalTime); // 처음 설정이 2.5f였음
		}
	}
}

void UAC_BulletSpawner::MonsterAttack_SetAndRunHomingPattern(TSubclassOf<AAllBulletBase> _BulletClass, int _BulletNums, float _BulletSpeed, float _BulletHomingPower, FLinearColor _BulletColor, bool _IsBulletTrailOn, float _BulletTrailLifeTime, float _BulletTrailWidth, float _DamageMultiply, float _BulletLifeTime, FVector _LocationOffset, FVector _BulletScale, float _TimerInterval, FVector _StartLocation, FVector _ForwardLocation, float _StartDirectionOffsetMin, float _StartDirectionOffsetMax, bool _CanDodge)
{
	if (CheckObjectPoolSubsystem() == false ||
		Owner == nullptr ||
		_BulletClass == nullptr) return;


	AAllMonsterBase* tmpOwner = Cast<AAllMonsterBase>(Owner);
	if (tmpOwner != nullptr)
	{
		if (IsValid(tmpOwner->GetTarget()))
		{
			HomingPattern_BulletClass = _BulletClass;
			HomingPattern_HomingTarget = tmpOwner->GetTarget();
			HomingPattern_MaxBulletNums = _BulletNums;
			HomingPattern_BulletSpeed = _BulletSpeed;
			HomingPattern_HomingPower = _BulletHomingPower;
			HomingPattern_BulletColor = _BulletColor;
			HomingPattern_IsBulletTrailOn = _IsBulletTrailOn;
			HomingPattern_BulletTrailLifeTime = _BulletTrailLifeTime;
			HomingPattern_BulletTrailWidth = _BulletTrailWidth;
			HomingPattern_DamageMultiply = _DamageMultiply;
			HomingPattern_BulletLifeTime = _BulletLifeTime;
			HomingPattern_LocationOffset = _LocationOffset;
			HomingPattern_BulletScale = _BulletScale;
			HomingPattern_TimeInterval = _TimerInterval;
			HomingPattern_StartLocation = _StartLocation;
			HomingPattern_ForwardLocation = _ForwardLocation;
			HomingPattern_BulletStartDirectionOffsetMin = _StartDirectionOffsetMin;
			HomingPattern_BulletStartDirectionOffsetMax = _StartDirectionOffsetMax;
			HomingPattern_CanDodge = _CanDodge;

			HomingPattern_CurBulletNums = 0;


			Owner->GetWorldTimerManager().SetTimer(
				HomingPattern_TimerHandle,
				this,
				&UAC_BulletSpawner::HomingPattern,
				HomingPattern_TimeInterval,
				true
			);
		}
		else return;
	}
	else return;
}

void UAC_BulletSpawner::HomingPattern()
{
	if (CheckObjectPoolSubsystem() == false ||
		Owner == nullptr
		) return;

	if (HomingPattern_BulletClass == nullptr)
	{
		if (GEngine != nullptr) GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Red, TEXT("AC_BulletSpawner::HomingPattern(): BulletClass Is Nullptr"));
		return;
	}


	if (ObjectPoolSubsystem->GetBulletByClass(HomingPattern_BulletClass) != nullptr)
	{
		AAllBulletBase* tmpBullet = ObjectPoolSubsystem->GetBulletByClass(HomingPattern_BulletClass);
		if (IsValid(tmpBullet))
		{
			if (IsValid(HomingPattern_HomingTarget))
			{
				UPrimitiveComponent* tmpComp = Cast<UPrimitiveComponent>(HomingPattern_HomingTarget->GetRootComponent());
				tmpBullet->SetHomingTarget(HomingPattern_HomingTarget, HomingPattern_HomingPower);
			}
			else
			{
				HomingPattern_CurBulletNums = 0;
				Owner->GetWorldTimerManager().ClearTimer(HomingPattern_TimerHandle);
				return;
			}

			HomingPattern_CurBulletNums++;

			if (HomingPattern_CurBulletNums == HomingPattern_MaxBulletNums)
			{
				HomingPattern_CurBulletNums = 0;
				Owner->GetWorldTimerManager().ClearTimer(HomingPattern_TimerHandle);
			}

			float tmpDamage = Owner->GetDamage();
			if (tmpDamage <= 0.0f) tmpDamage = 1.0f;


			tmpBullet->SetActorScale3D(HomingPattern_BulletScale);
			tmpBullet->GetRootComponent()->SetWorldLocation(HomingPattern_StartLocation + HomingPattern_LocationOffset);
			tmpBullet->SetActive(true, FName("EnemyAttack"));
			tmpBullet->SetSpeed(HomingPattern_BulletSpeed);
			tmpBullet->SetLifeTime(HomingPattern_BulletLifeTime);
			tmpBullet->SetDamage(tmpDamage * HomingPattern_DamageMultiply);
			tmpBullet->SetBulletTrailOnOff(HomingPattern_IsBulletTrailOn);
			tmpBullet->ChangeMeshColor(HomingPattern_BulletColor);
			tmpBullet->SetBulletTrailColor(HomingPattern_BulletColor);
			tmpBullet->SetBulletTrailLifeTime(HomingPattern_BulletTrailLifeTime);
			tmpBullet->SetBulletTrailRibbonWidth(HomingPattern_BulletTrailWidth);
			tmpBullet->SetCanDodge(HomingPattern_CanDodge);

			float tmpx = FMath::RandRange(HomingPattern_BulletStartDirectionOffsetMin, HomingPattern_BulletStartDirectionOffsetMax);
			float tmpy = FMath::RandRange(HomingPattern_BulletStartDirectionOffsetMin, HomingPattern_BulletStartDirectionOffsetMax);
			float tmpz = FMath::RandRange(HomingPattern_BulletStartDirectionOffsetMin, HomingPattern_BulletStartDirectionOffsetMax);
			FVector tmpForwardLoc = HomingPattern_ForwardLocation + FVector(tmpx, tmpy, tmpz);
			FVector tmpDir = (tmpForwardLoc - HomingPattern_StartLocation).GetSafeNormal();
			tmpBullet->FireInDirection(tmpDir);
		}
	}
	else
	{
		if (GEngine != nullptr) GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Red, TEXT("AC_BulletSpawner::HomingPattern(): Not Enough This Bullet"));
		return;
	}
}

void UAC_BulletSpawner::SpawnAOEBullet(FVector _StartLocation, float _LifeTime, float _Damage, FVector _ChangeScale3DRatio)
{
	if (CheckObjectPoolSubsystem() == false ||
		Owner == nullptr
		) return;

	if (ObjectPoolSubsystem->GetBulletEnemyAOERing() != nullptr)
	{
		ABullet_Enemy_AOERing* tmpBullet = ObjectPoolSubsystem->GetBulletEnemyAOERing();
		if (IsValid(tmpBullet))
		{
			tmpBullet->GetRootComponent()->SetWorldLocation(_StartLocation);
			tmpBullet->SetActive(true, FName("EnemyAttack"));
			tmpBullet->SetLifeTime(_LifeTime);
			tmpBullet->SetDamage(_Damage);
			tmpBullet->SetChangeScale3DRatio(_ChangeScale3DRatio);
			tmpBullet->TimerHandleFunc_RunChangeScale3D();
		}
		else
		{
			if (GEngine != nullptr) GEngine->AddOnScreenDebugMessage(-1, 3.0f, FColor::Red, TEXT("AC_BulletSpawner::FireAOEBullet(): Bullet is nullptr!"));
			return;
		}
	}
}

void UAC_BulletSpawner::StopAllBulletsByType(ESTOPBULLETTYPE _StopBulletType)
{
	if (ObjectPoolSubsystem == nullptr) return;


	ObjectPoolSubsystem->StopBullets(_StopBulletType);
}
