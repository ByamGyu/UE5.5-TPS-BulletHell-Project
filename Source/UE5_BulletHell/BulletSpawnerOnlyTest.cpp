#include "BulletSpawnerOnlyTest.h"

#include "ObjectPoolSubsystem.h"

#include "Bullet_Test.h"
#include "Bullet_Boss.h"
#include "MyMaths.h"

#include "GameFramework/ProjectileMovementComponent.h"





ABulletSpawnerOnlyTest::ABulletSpawnerOnlyTest()
{
	// 언리얼 에디터에서 디테일 창 조작하면서 즉각적으로 패턴 확인하는 용도의 클래스임
	// 절대 정식 클래스 아님. 실수로 어딘가에 배치하지 말 것!!!


	PrimaryActorTick.bCanEverTick = true;


	Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
	static ConstructorHelpers::FObjectFinder<UStaticMesh> SM(TEXT("/Script/Engine.StaticMesh'/Engine/BasicShapes/Cylinder.Cylinder'"));
	if (SM.Succeeded()) Mesh->SetStaticMesh(SM.Object);

	RootComponent = Mesh;


	// 디폴트 변수
	DefaultBulletNums = 0;
	DefaultBulletSpeed = 500.0f;
	DefaultRadiusMin = 0.0f;
	DefaultRadiusMax = 100.0f;
	DefaultRadiusStart = 0.0f;
	DefaultRadiusEnd = 180.0f;
	DefaultSpiralStep = 10.0f;
	DefaultRollDegree = 0.0f;

	// 특정 패턴 작동 bool 변수
	Active_CircularPattern = false;
	Active_RandomCirclePattern = false;
	Active_SpiralPattern = false;
	Active_RandomSpiralPattern = false;
	Active_CrossPattern = false;

	// 딜레이를 이용한 원형 탄막 관련 변수들
	Active_CircleIntervalPattern = false;
	CircleIntervalPattern_TimeInterval = 0.02f;
	CircleIntervalPattern_AngleStep = 6.0f;
	CircleIntervalPattern_CurBulletNums = 0;
	CircleIntervalPattern_MaxBulletNums = 300;

	// 딜레이를 이용한 원형 낙하 탄막
	Active_CircleIntervalDropPattern = false;
	CircleIntervalDropPattern_TimeInterval = 0.02f;
	CircleIntervalDropPattern_AngleStep = 6.0f;
	CircleIntervalDropPattern_CurBulletNums = 0;
	CircleIntervalDropPattern_MaxBulletNums = 150;
}

void ABulletSpawnerOnlyTest::BeginPlay()
{
	Super::BeginPlay();
	

	ObjectPoolSubsystem = GetWorld()->GetSubsystem<UObjectPoolSubsystem>();
}

void ABulletSpawnerOnlyTest::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);


	if (Active_CircularPattern == true) CirclePattern(DefaultBulletNums, DefaultBulletSpeed, DefaultRollDegree);
	if (Active_RandomCirclePattern == true) RandomCirclePattern(DefaultBulletNums, DefaultBulletSpeed, DefaultRadiusMin, DefaultRadiusMax);
	if (Active_SpiralPattern == true) SpiralPattern(DefaultBulletNums, DefaultBulletSpeed, DefaultRadiusStart, DefaultRadiusEnd, DefaultRollDegree, DefaultSpiralStep);
	if (Active_RandomSpiralPattern == true) RandomSpiralPattern(DefaultBulletNums, DefaultBulletSpeed, DefaultRadiusStart, DefaultRadiusEnd, DefaultSpiralStep);
	if (Active_CrossPattern == true) CrossPattern(DefaultBulletNums, DefaultBulletSpeed, DefaultRadiusStart, DefaultRadiusEnd, DefaultRollDegree);
	if (Active_CircleIntervalPattern == true) RunCircleIntervalPattern();
	if (Active_CircleIntervalDropPattern == true) RunCircleIntervalDropPattern();
}

void ABulletSpawnerOnlyTest::CirclePattern(int BulletNums, float BulletSpeed, float RollDegree)
{
	// 원형 탄막(원의 중심에서 동일한 간격으로 발사)
	if (ObjectPoolSubsystem == nullptr) return;
	

	float AngleStep = 360.0f / BulletNums;

	// 시작하는 순간의 전방 벡터
	FVector CurForwardVec = GetActorForwardVector();
	FQuat QuatRotation;

	// 쿼터니언 정보 갱신
	{
		FVector tmpDir = FVector(FMath::Cos(FMath::DegreesToRadians(0.0f)), FMath::Sin(FMath::DegreesToRadians(0.0f)), 0.0f);
		//QuatRotation = CalculVectorRotationQuaternion(tmpDir, CurForwardVec, RollDegree);
		QuatRotation = MyMath::CalculVectorRotationQuaternion(tmpDir, CurForwardVec, RollDegree);
	}


	// 탄환의 개수만큼 반복
	for (int i = 0; i < BulletNums; i++)
	{
		float Angle = AngleStep * i; // 현재 각도
		FVector tmpDir = FVector(FMath::Cos(FMath::DegreesToRadians(Angle)), FMath::Sin(FMath::DegreesToRadians(Angle)), 0.0f);


		// 오브젝트 풀에서 탄환 가져오기
		ABullet_Boss* tmpBullet = ObjectPoolSubsystem->GetBulletBoss();
		if (tmpBullet != nullptr)
		{
			tmpBullet->SetActorLocation(GetActorLocation() + FVector(0.0f, 0.0f, 100.0f));
			tmpBullet->SetActive(true, FName("EnemyAttack"));
			tmpBullet->SetLifeTime(5.0f);
			tmpBullet->SetDamage(1.0f);
			tmpBullet->SetSpeed(BulletSpeed);
			

			// 쿼터니언 값이 있으면
			if (QuatRotation != FQuat::Identity)
			{
				// 쿼터니언 회전을 적용하여 벡터를 회전 시킴
				tmpDir = QuatRotation.RotateVector(tmpDir);
			}

			tmpBullet->FireInDirection(tmpDir);
		}
	}

	// 모든 탄환의 발사가 완료되면 bool변수를 false로 전환
	Active_CircularPattern = false;
}

void ABulletSpawnerOnlyTest::RandomCirclePattern(int BulletNums, float BulletSpeed, float RadiusMin, float RadiusMax)
{
	// 랜덤 원형 탄막(원의 중심에서 랜덤한 방향과 랜덤한 위치(Radius값)에서 발사)
	if (ObjectPoolSubsystem == nullptr || 
		Active_RandomCirclePattern == false
		) return;


	for (int i = 0; i < BulletNums; i++)
	{
		float Radius = FMath::FRandRange(RadiusMin, RadiusMax);
		float Angle = FMath::FRandRange(0.0f, 360.0f);

		FVector tmpDir = FVector(FMath::Cos(FMath::DegreesToRadians(Angle)), FMath::Sin(FMath::DegreesToRadians(Angle)), 0.0f);
		FVector StartLocation = GetActorLocation() + Radius * tmpDir;

		// 오브젝트 풀에서 탄환 가져오기
		ABullet_Boss* tmpBullet = ObjectPoolSubsystem->GetBulletBoss();
		if (tmpBullet != nullptr)
		{
			tmpBullet->SetActorLocation(StartLocation);
			tmpBullet->SetActive(true, FName("EnemyAttack"));
			tmpBullet->SetSpeed(BulletSpeed);
			tmpBullet->SetLifeTime(5.0f);
			tmpBullet->SetDamage(1.0f);

			tmpBullet->FireInDirection(tmpDir);
		}
	}

	// 모든 탄환의 발사가 완료되면 bool변수를 false로 전환
	Active_RandomCirclePattern = false;
}

void ABulletSpawnerOnlyTest::SpiralPattern(int BulletNums, float BulletSpeed, float StartRadius, float EndRadius, float RollDegree, float AngleMulitply)
{
	// 정면 기준 호를 그리는 탄막
	if (ObjectPoolSubsystem == nullptr ||
		Active_SpiralPattern == false
		) return;

	// 사용 Tip
	// 1. StartRadius는 정면 벡터를 기준으로 계산됨. -45일 경우 왼쪽 45도 각도임
	// 2. AngleMulitply로 간격을 곱하여 넓힐 수 있음. 예를 들어 StartRadius와 EndRadius가 각각 -45, 45이고
	// AngleMulitply가 2일 경우, StartRadius와 EndRadius가 -90, 90인 효과를 가짐


	// 탄환 간격
	float RadiusStep = (EndRadius - StartRadius) / BulletNums;
	// 중간 탄환 번호
	int MiddleBullet = BulletNums / 2;
	// 시작하는 순간의 전방 벡터
	FVector CurForwardVec = GetActorForwardVector();
	FQuat QuatRotation;

	// 쿼터니언 정보 갱신
	{
		float Radius = StartRadius + RadiusStep * MiddleBullet;
		float Angle = AngleMulitply * Radius;
		FVector tmpDir = FVector(FMath::Cos(FMath::DegreesToRadians(Angle)), FMath::Sin(FMath::DegreesToRadians(Angle)), 0.0f);

		//QuatRotation = CalculVectorRotationQuaternion(tmpDir, CurForwardVec, RollDegree);
		QuatRotation = MyMath::CalculVectorRotationQuaternion(tmpDir, CurForwardVec, RollDegree);
	}

	for (int i = 0; i < BulletNums; i++)
	{
		// i번째 탄환의 시작위치로부터의 거리
		float Radius = StartRadius + RadiusStep * i;
		// 최종 각도(탄환 간격의 크기가 AngleMulitply 만큼 배가 됨)
		float Angle = AngleMulitply * Radius;

		FVector tmpDir = FVector(FMath::Cos(FMath::DegreesToRadians(Angle)), FMath::Sin(FMath::DegreesToRadians(Angle)), 0.0f);

		// 쿼터니언 값이 있으면
		if (QuatRotation != FQuat::Identity)
		{
			// 쿼터니언 회전을 적용하여 벡터를 회전 시킴
			tmpDir = QuatRotation.RotateVector(tmpDir);
		}

		// 오브젝트 풀에서 탄환 가져오기
		ABullet_Boss* tmpBullet = ObjectPoolSubsystem->GetBulletBoss();
		if (tmpBullet != nullptr)
		{
			tmpBullet->SetActorLocation(GetActorLocation() + FVector(0.0f, 0.0f, 100.0f));
			tmpBullet->SetActive(true, FName("EnemyAttack"));
			tmpBullet->SetSpeed(BulletSpeed);
			tmpBullet->SetLifeTime(5.0f);
			tmpBullet->SetDamage(1.0f);

			tmpBullet->FireInDirection(tmpDir);
		}


		Active_SpiralPattern = false;
	}
}

void ABulletSpawnerOnlyTest::RandomSpiralPattern(int BulletNums, float BulletSpeed, float StartRadius, float EndRadius, float AngleMulitply)
{
	// 랜덤하게 정면 기준 호를 그리는 탄막
	if (ObjectPoolSubsystem == nullptr || 
		Active_RandomSpiralPattern == false
		) return;

	// 사용 Tip.
	// 위 함수 SpiralPattern에 적혀있음


	for (int i = 0; i < BulletNums; i++)
	{
		// StartRadius와 EndRadius 사이 중 랜덤
		float Radius = FMath::FRandRange(StartRadius, EndRadius);
		// 최종 각도(탄환 간격의 크기가 AngleMulitply 만큼 배가 됨)
		float Angle = AngleMulitply * Radius;

		FVector tmpDir = FVector(FMath::Cos(FMath::DegreesToRadians(Angle)), FMath::Sin(FMath::DegreesToRadians(Angle)), 0.0f);

		// 오브젝트 풀에서 탄환 가져오기
		ABullet_Boss* tmpBullet = ObjectPoolSubsystem->GetBulletBoss();
		if (tmpBullet != nullptr)
		{
			tmpBullet->SetActorLocation(GetActorLocation() + FVector(0.0f, 0.0f, 100.0f));
			tmpBullet->SetActive(true, FName("EnemyAttack"));
			tmpBullet->SetSpeed(BulletSpeed);
			tmpBullet->SetLifeTime(5.0f);
			tmpBullet->SetDamage(1.0f);

			tmpBullet->FireInDirection(tmpDir);
		}


		Active_RandomSpiralPattern = false;
	}
}

void ABulletSpawnerOnlyTest::CrossPattern(int BulletNums, float BulletSpeed, float StartRadius, float EndRadius, float RollDegree, float AngleMultiply)
{
	// + 모양 탄막 패턴
	// 사용 Tip
	// 1. StartRadius는 정면 벡터를 기준으로 계산됨. -45일 경우 왼쪽 45도 각도임
	// 2. AngleMulitply로 간격을 곱하여 넓힐 수 있음. 예를 들어 StartRadius와 EndRadius가 각각 -45, 45이고
	// AngleMulitply가 2일 경우, StartRadius와 EndRadius가 -90, 90인 효과를 가짐
	if (ObjectPoolSubsystem == nullptr || 
		Active_CrossPattern == false
		) return;


	// 시작 위치와 끝 지점 사이 간격 / 탄환 개수 = 탄환 간격
	float RadiusStep = (EndRadius - StartRadius) / BulletNums;
	// 시작하는 순간의 전방 벡터
	FVector CurForwardVec = GetActorForwardVector();
	// 중간 탄환을 기준으로 회전시키는데 필요한 변수
	int middleBullet = BulletNums / 2;
	// 벡터를 회전시킬 정보를 가진 쿼터니언 변수
	FQuat QuatRotation;


	// 캐릭터 회전에 따른 발사 방향을 조절하기 위해서는 쿼터니언으로 각도 차 만큼 벡터를 회전시켜야 함.
	// 쿼터니언 변수에 정보 기록하기 (중요)
	// 첫 번째 탄환 말고 중간 탄환을 기준으로 계산해야함. 첫 번째 탄환으로 하면 모든 탄환이 너무 치우쳐서 회전함.

	// 좌우 발사에 맞게 쿼터니언 정보 갱신하기
	{
		// 중간 탄환을 기준으로 계산함
		float Radius = StartRadius + RadiusStep * middleBullet;
		float Angle = AngleMultiply * Radius;
		FVector tmpDir = FVector(FMath::Cos(FMath::DegreesToRadians(Angle)), FMath::Sin(FMath::DegreesToRadians(Angle)), 0.0f);

		//QuatRotation = CalculVectorRotationQuaternion(tmpDir, CurForwardVec, RollDegree);
		QuatRotation = MyMath::CalculVectorRotationQuaternion(tmpDir, CurForwardVec, RollDegree);
	}

	// 좌우 발사
	for (int i = 0; i < BulletNums; i++)
	{
		// i번째 탄환의 시작위치로부터의 거리
		float Radius = StartRadius + RadiusStep * i;
		// 현재 탄환의 각도(탄환 간격의 크기가 AngleMultiply 만큼 배가 됨)
		float Angle = AngleMultiply * Radius;
		// 현재 탄환을 기준으로 좌우 호를 그리는 벡터 방향
		FVector tmpDir = FVector(FMath::Cos(FMath::DegreesToRadians(Angle)), FMath::Sin(FMath::DegreesToRadians(Angle)), 0.0f);

		// 쿼터니언 값이 있으면
		if (QuatRotation != FQuat::Identity)
		{
			// 쿼터니언 회전을 적용하여 벡터를 회전 시킴
			tmpDir = QuatRotation.RotateVector(tmpDir);
		}

		// 오브젝트 풀에서 탄환 가져오기
		ABullet_Boss* tmpBullet = ObjectPoolSubsystem->GetBulletBoss();
		if (tmpBullet != nullptr)
		{
			tmpBullet->SetActorLocation(GetActorLocation() + FVector(0.0f, 0.0f, 100.0f) + (tmpDir * 350.0f));
			tmpBullet->SetActive(true, FName("EnemyAttack"));
			tmpBullet->SetSpeed(BulletSpeed);
			tmpBullet->SetLifeTime(5.0f);
			tmpBullet->SetDamage(1.0f);

			tmpBullet->FireInDirection(tmpDir);
		}
	}

	// 상하 발사에 맞게 쿼터니언 정보 갱신하기
	{
		// 중간 탄환을 기준으로 계산함
		float Radius = StartRadius + RadiusStep * middleBullet;
		float Angle = AngleMultiply * Radius;
		FVector tmpDir = FVector(FMath::Cos(FMath::DegreesToRadians(Angle)), 0.0f, FMath::Sin(FMath::DegreesToRadians(Angle)));

		//QuatRotation = CalculVectorRotationQuaternion(tmpDir, CurForwardVec, RollDegree);
		QuatRotation = MyMath::CalculVectorRotationQuaternion(tmpDir, CurForwardVec, RollDegree);
	}

	// 상하 발사
	for (int i = 0; i < BulletNums; i++)
	{
		// i번째 탄환의 시작위치로부터의 거리
		float Radius = StartRadius + RadiusStep * i;
		// 최종 각도(탄환 간격의 크기가 AngleMultiply 만큼 배가 됨)
		float Angle = AngleMultiply * Radius;
		// 현재 탄환을 기준으로 상하 호를 그리는 벡터 방향
		FVector tmpDir = FVector(FMath::Cos(FMath::DegreesToRadians(Angle)), 0.0f, FMath::Sin(FMath::DegreesToRadians(Angle)));

		// 쿼터니언 값이 있으면
		if (QuatRotation != FQuat::Identity)
		{
			// 쿼터니언 회전을 적용하여 벡터를 회전 시킴
			tmpDir = QuatRotation.RotateVector(tmpDir);
		}

		// 오브젝트 풀에서 탄환 가져오기
		ABullet_Boss* tmpBullet = ObjectPoolSubsystem->GetBulletBoss();
		if (tmpBullet != nullptr)
		{
			tmpBullet->SetActorLocation(GetActorLocation() + FVector(0.0f, 0.0f, 100.0f) + (tmpDir * 350.0f));
			tmpBullet->SetActive(true, FName("EnemyAttack"));
			tmpBullet->SetSpeed(BulletSpeed);
			tmpBullet->SetLifeTime(5.0f);
			tmpBullet->SetDamage(1.0f);

			tmpBullet->FireInDirection(tmpDir);
		}
	}

	Active_CrossPattern = false;
}

void ABulletSpawnerOnlyTest::RunCircleIntervalPattern()
{
	// 딜레이를 이용한 원형 낙하 탄막
	if (ObjectPoolSubsystem == nullptr || 
		Active_CircleIntervalPattern == false
		) return;


	CircleIntervalPattern_CurBulletNums = 0;
	GetWorldTimerManager().SetTimer
	(
		CircleIntervalPattern_TimerHandle,
		this,
		&ABulletSpawnerOnlyTest::CircleIntervalPattern,
		CircleIntervalPattern_TimeInterval,
		true,
		-1.0f
	);
}

void ABulletSpawnerOnlyTest::CircleIntervalPattern()
{
	if (ObjectPoolSubsystem == nullptr) return;


	Active_CircleIntervalPattern = false;
	CircleIntervalPattern_CurBulletNums++;

	if (CircleIntervalPattern_CurBulletNums == CircleIntervalPattern_MaxBulletNums)
	{
		CircleIntervalPattern_CurBulletNums = 0;
		GetWorldTimerManager().ClearTimer(CircleIntervalPattern_TimerHandle);
	}
	else
	{
		float Angle = CircleIntervalPattern_AngleStep * CircleIntervalPattern_CurBulletNums; // 현재 발사 방향
		FVector tmpDir = FVector(FMath::Cos(FMath::DegreesToRadians(Angle)), FMath::Sin(FMath::DegreesToRadians(Angle)), 0.0f);

		// 오브젝트 풀에서 탄환 가져오기
		ABullet_Boss* tmpBullet = ObjectPoolSubsystem->GetBulletBoss();
		if (tmpBullet != nullptr)
		{
			tmpBullet->SetActorLocation(GetActorLocation() + FVector(0.0f, 0.0f, 100.0f));
			tmpBullet->SetActive(true, FName("EnemyAttack"));
			tmpBullet->SetBulletTrailOnOff(false); // SetActive 뒤에 실행되어야 함!
			//tmpBullet->SetBulletTrailColor(FVector(0.048172f, 0.863157f, 0.061246));
			tmpBullet->SetSpeed(DefaultBulletSpeed);
			tmpBullet->SetLifeTime(10.0f);
			tmpBullet->SetDamage(1.0f);

			//// 호밍 테스트 용도(잘 동작함)
			//if (HomingTarget != nullptr)
			//{
			//	//UPrimitiveComponent* tmpComp = Cast<UPrimitiveComponent>(HomingTarget->GetRootComponent());
			//	tmpBullet->SetHomingTarget(HomingTarget);
			//}

			tmpBullet->FireInDirection(tmpDir);
		}
	}
}

void ABulletSpawnerOnlyTest::RunCircleIntervalDropPattern()
{
	// 딜레이를 이용한 원형 낙하 탄막
	if (ObjectPoolSubsystem == nullptr || 
		Active_CircleIntervalDropPattern == false
		) return;


	CircleIntervalDropPattern_CurBulletNums = 0;
	GetWorldTimerManager().SetTimer
	(
		CircleIntervalDropPattern_TimerHandle,
		this,
		&ABulletSpawnerOnlyTest::CircleIntervalDropPattern,
		CircleIntervalDropPattern_TimeInterval,
		true,
		-1.0f
	);
}

void ABulletSpawnerOnlyTest::CircleIntervalDropPattern()
{
	if (ObjectPoolSubsystem == nullptr) return;


	Active_CircleIntervalDropPattern = false;
	CircleIntervalDropPattern_CurBulletNums++;

	// 탄환 한 줄(원 둘레) 출력될 때 마다 중력 작동 시간 늘리기
	int tmp = 360 / CircleIntervalDropPattern_AngleStep;
	if (CircleIntervalDropPattern_CurBulletNums % tmp == 0)
	{
		// 0.15초씩 늘리기
		CircleIntervalDropPattern_GravityIntervalTime += 0.15f;
	}


	if (CircleIntervalDropPattern_CurBulletNums == CircleIntervalDropPattern_MaxBulletNums)
	{
		CircleIntervalDropPattern_CurBulletNums = 0;
		CircleIntervalDropPattern_GravityIntervalTime = CircleIntervalDropPattern_DefaultGravityIntervalTime;
		GetWorldTimerManager().ClearTimer(CircleIntervalDropPattern_TimerHandle);
	}
	else
	{
		float Angle = CircleIntervalDropPattern_AngleStep * CircleIntervalDropPattern_CurBulletNums; // 현재 발사 방향
		FVector tmpDir = FVector(FMath::Cos(FMath::DegreesToRadians(Angle)), FMath::Sin(FMath::DegreesToRadians(Angle)), 0.0f);


		// 오브젝트 풀에서 탄환 가져오기
		ABullet_Boss* tmpBullet = ObjectPoolSubsystem->GetBulletBoss();
		if (tmpBullet != nullptr)
		{
			FVector StartLoc = GetActorLocation() + FVector(0.0f, 0.0f, 200.0f);
			// (tmpDir * 300.0f) 중심으로부터의 거리
			// (tmpDir * CircleIntervalDropPattern_CurBulletNums * 5.0f) 탄환 별 퍼져나가는 거리
			FVector tmpLoc = GetActorLocation() + FVector(0.0f, 0.0f, 200.0f) + (tmpDir * 300.0f) + (tmpDir * CircleIntervalDropPattern_CurBulletNums * 5.0f);

			// SetActive가 SetActorLocation 직후에 실행되야 함(이펙트 늘어짐 문제 발생 때문)			
			tmpBullet->SetActorLocation(StartLoc);
			tmpBullet->SetActive(true, FName("EnemyAttack"));
			tmpBullet->SetBulletTrailOnOff(false); // SetActive 뒤에 실행되어야 함!
			//tmpBullet->SetBulletTrailColor(FVector(0.048172f, 0.863157f, 0.061246));
			tmpBullet->SetLifeTime(10.0f);
			tmpBullet->SetDamage(1.0f);
			tmpBullet->SetMoveToLocLerp(StartLoc, tmpLoc, 0.5f, 75, 0.0f, true);
			tmpBullet->LerpMove_SetGravityActiveTimeLatency(CircleIntervalDropPattern_GravityIntervalTime); // 처음 설정이 2.5f였음
		}
	}
}