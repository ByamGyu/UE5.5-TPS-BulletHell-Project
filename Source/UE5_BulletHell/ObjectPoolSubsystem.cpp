#include "ObjectPoolSubsystem.h"

#include "AllBulletBase.h"
#include "Bullet_Test.h"
#include "Bullet_Rifle.h"
#include "Bullet_Shotgun.h"

#include "Bullet_Boss.h"
#include "Bullet_Turret1.h"
#include "Bullet_Enemy_Range1.h"
#include "Bullet_Enemy_Homing.h"
#include "Bullet_Enemy_AOERing.h"
#include "Bullet_Enemy_Siege1.h"

#include "Enemy_Turret1.h"
#include "Enemy_Melee1.h"
#include "Enemy_Range1.h"
#include "Enemy_Siege1.h"
#include "Enemy_SuicideBomber.h"

#include "DamageIndicator.h"
#include "MonsterDropScoreActor.h"



UObjectPoolSubsystem::UObjectPoolSubsystem()
{
	// 클래스 정보들 설정하기 (C++ ver로 하려면)
	//Bullet_TestClass = ABullet_Test::StaticClass();
	//Bullet_RifleClass = ABullet_Rifle::StaticClass();
	
	
	// BP 클래스 정보
	static ConstructorHelpers::FClassFinder<ABullet_Test> BP_BulletTEST(TEXT("/Game/MyFolder/Bullets/BP_Bullet_Test"));
	if (BP_BulletTEST.Succeeded()) Bullet_TestClass = BP_BulletTEST.Class;
	static ConstructorHelpers::FClassFinder<ABullet_Rifle> BP_BulletRifle(TEXT("/Game/MyFolder/Bullets/BP_Bullet_Rifle"));
	if (BP_BulletRifle.Succeeded()) Bullet_RifleClass = BP_BulletRifle.Class;
	static ConstructorHelpers::FClassFinder<ABullet_Shotgun> BP_BulletShotgun(TEXT("/Game/MyFolder/Bullets/BP_Bullet_Shotgun"));
	if (BP_BulletShotgun.Succeeded()) Bullet_ShotgunClass = BP_BulletShotgun.Class;
		
	static ConstructorHelpers::FClassFinder<ABullet_Boss> BP_BulletBoss(TEXT("/Game/MyFolder/Bullets/BP_Bullet_Boss"));
	if (BP_BulletBoss.Succeeded()) Bullet_BossClass = BP_BulletBoss.Class;
	static ConstructorHelpers::FClassFinder<ABullet_Turret1> BP_BulletTurret1(TEXT("/Game/MyFolder/Bullets/BP_Bullet_Turret1"));
	if (BP_BulletTurret1.Succeeded()) Bullet_Turret1Class = BP_BulletTurret1.Class;
	static ConstructorHelpers::FClassFinder<ABullet_Enemy_Range1> BP_BulletEnemyRange1(TEXT("/Game/MyFolder/Bullets/BP_Bullet_Enemy_Range1"));
	if (BP_BulletEnemyRange1.Succeeded()) Bullet_EnemyRange1Class = BP_BulletEnemyRange1.Class;
	static ConstructorHelpers::FClassFinder<ABullet_Enemy_Homing> BP_BulletEnemyHoming(TEXT("/Game/MyFolder/Bullets/BP_Bullet_Enemy_Homing"));
	if (BP_BulletEnemyHoming.Succeeded()) Bullet_EnemyHomingClass = BP_BulletEnemyHoming.Class;
	static ConstructorHelpers::FClassFinder<ABullet_Enemy_AOERing> BP_BulletEnemyAOERing(TEXT("/Game/MyFolder/Bullets/BP_Bullet_Enemy_AOERing"));
	if (BP_BulletEnemyAOERing.Succeeded()) Bullet_EnemyAOERingClass = BP_BulletEnemyAOERing.Class;
	static ConstructorHelpers::FClassFinder<ABullet_Enemy_Siege1> BP_BulletEnemySiege1(TEXT("/Game/MyFolder/Bullets/BP_Bullet_Enemy_Seige1"));
	if (BP_BulletEnemySiege1.Succeeded()) Bullet_EnemySiege1Class = BP_BulletEnemySiege1.Class;


	static ConstructorHelpers::FClassFinder<AEnemy_Range1> BP_EnemyRange1(TEXT("/Game/MyFolder/EnemyCharacters/Range1/BP_Enemy_Range1"));
	if (BP_EnemyRange1.Succeeded()) Character_EnemyRange1Class = BP_EnemyRange1.Class;
	static ConstructorHelpers::FClassFinder<AEnemy_Siege1> BP_EnemySiege1(TEXT("/Game/MyFolder/EnemyCharacters/Siege1/BP_Enemy_Siege1"));
	if (BP_EnemySiege1.Succeeded()) Character_EnemySiege1Class = BP_EnemySiege1.Class;
	static ConstructorHelpers::FClassFinder<AEnemy_Melee1> BP_EnemyMelee1(TEXT("/Game/MyFolder/EnemyCharacters/Melee1/BP_Enemy_Melee1"));
	if (BP_EnemyMelee1.Succeeded()) Character_EnemyMelee1Class = BP_EnemyMelee1.Class;
	static ConstructorHelpers::FClassFinder<AEnemy_Turret1> BP_EnemyTurret1(TEXT("/Game/MyFolder/EnemyCharacters/Turret1/BP_Enemy_Turret1"));
	if (BP_EnemyTurret1.Succeeded()) Character_EnemyTurret1Class = BP_EnemyTurret1.Class;
	static ConstructorHelpers::FClassFinder<AEnemy_SuicideBomber> BP_EnemySuicideBomber(TEXT("/Game/MyFolder/EnemyCharacters/SuicideBomber/BP_Enemy_SuicideBomber"));
	if (BP_EnemySuicideBomber.Succeeded()) Character_EnemySuicideBomberClass = BP_EnemySuicideBomber.Class;

	
	static ConstructorHelpers::FClassFinder<ADamageIndicator> BP_DamageIndicator(TEXT("/Game/MyFolder/UI/BP_DamageIndicator"));
	if (BP_DamageIndicator.Succeeded()) DamageIndicatorClass = BP_DamageIndicator.Class;
	static ConstructorHelpers::FClassFinder<AMonsterDropScoreActor> BP_MonsterDropScoreActor(TEXT("/Game/MyFolder/MyActors/BP_MonsterDropScore"));
	if (BP_MonsterDropScoreActor.Succeeded()) MonsterDropScoreActorClass = BP_MonsterDropScoreActor.Class;


	// !!!혹시 BP 클래스 위 처럼 받아왔는데 안되면 프로젝트 다 밀고 다시 리빌드 바람!!!


	// 배열들 확실히 비워주기
	ClearAllArr();
}

void UObjectPoolSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);


	// ********** 오브젝트 풀링 과정 **********
	// 1. 액터를 스폰(보이지 않는 곳, 혹은 안보이게)
	// 2. 스폰된 액터는 반드시 초기화(== 비활성화) 시켜야 한다.
	// 3. 원하는 갯수 만큼 생성하고 배열 형태로 저장한다. (배열이 효율적임)
	// 4. 가져다 쓸 때는 활성화 여부를 가지고 쓰며, 여러가지 설정을 입력한다.
	// 5. 다 썼거나 수명이 다 하면 비활성화 상태로 둔다. (절대 삭제하면 안됨)


	// 오브젝트 생성 시점 델리게이트 걸기
	if (UWorld* World = GetWorld())
	{
		World->OnWorldBeginPlay.AddUObject(this, &UObjectPoolSubsystem::OnWorldBeginPlayCall);
	}
}

void UObjectPoolSubsystem::PostInitialize()
{
	Super::PostInitialize();
}

void UObjectPoolSubsystem::Deinitialize()
{
	// 소멸자 같은 역할
	Super::Deinitialize();	
}

void UObjectPoolSubsystem::OnWorldBeginPlayCall()
{
	// Subsystem 생명 주기로 인한 오브젝트 미리 생성이 총 두 번 일어나는 현상 막는 코드
	// (델리게이트로 월드가 실행될 때 딱 한번만 호출되도록 함)

	//if (GEngine != nullptr) GEngine->AddOnScreenDebugMessage(-1, 10, FColor::Red, TEXT("ObjectPoolSubsystem::OnWorldBeginPlay() Call!"));
	
	
	CreateAllObjects();
}

void UObjectPoolSubsystem::CreateAllObjects()
{
	// 라이플 탄환
	if (Bullet_RifleClass != nullptr)
	{
		for (int i = 0; i < 50; i++)
		{
			ABullet_Rifle* tmpBullet = GetWorld()->SpawnActor<ABullet_Rifle>(Bullet_RifleClass, FVector(0.0f, 0.0f, 0.0f), FRotator::ZeroRotator);
			if (IsValid(tmpBullet))
			{
				tmpBullet->SetActive(false, FName("NoCollision"));

				arr_BulletRifle.Add(tmpBullet);
			}
		}
	}
	else if (GEngine != nullptr) GEngine->AddOnScreenDebugMessage(-1, 10, FColor::Red, TEXT("ObjectPoolSubsystem::CreateAllObjects() ABullet_Rifle Class Info Is nullptr"));

	// 샷건 탄환
	if (Bullet_ShotgunClass != nullptr)
	{
		for (int i = 0; i < 50; i++)
		{
			ABullet_Shotgun* tmpBullet = GetWorld()->SpawnActor<ABullet_Shotgun>(Bullet_ShotgunClass, FVector(0.0f, 0.0f, 0.0f), FRotator::ZeroRotator);
			if (IsValid(tmpBullet))
			{
				tmpBullet->SetActive(false, FName("NoCollision"));

				arr_BulletShotgun.Add(tmpBullet);
			}
		}
	}
	else if (GEngine != nullptr) GEngine->AddOnScreenDebugMessage(-1, 10, FColor::Red, TEXT("ObjectPoolSubsystem::CreateAllObjects() ABullet_Rifle Class Info Is nullptr"));


	// 보스 탄환
	if (Bullet_BossClass != nullptr)
	{
		for (int i = 0; i < 1000; i++)
		{
			ABullet_Boss* tmpBullet = GetWorld()->SpawnActor<ABullet_Boss>(Bullet_BossClass, FVector(0.0f, 0.0f, 0.0f), FRotator::ZeroRotator);
			if (IsValid(tmpBullet))
			{
				tmpBullet->SetActive(false, FName("NoCollision"));

				arr_BulletBoss.Add(tmpBullet);
			}
		}
	}
	else if (GEngine != nullptr) GEngine->AddOnScreenDebugMessage(-1, 10, FColor::Red, TEXT("ObjectPoolSubsystem::CreateAllObjects() ABullet_Boss Class Info Is nullptr"));

	// 터렛 탄환
	if (Bullet_Turret1Class != nullptr)
	{
		for (int i = 0; i < 20; i++)
		{
			ABullet_Turret1* tmpBullet = GetWorld()->SpawnActor<ABullet_Turret1>(Bullet_Turret1Class, FVector(0.0f, 0.0f, 0.0f), FRotator::ZeroRotator);
			if (IsValid(tmpBullet))
			{
				tmpBullet->SetActive(false, FName("NoCollision"));

				arr_BulletTurret1.Add(tmpBullet);
			}
		}
	}
	else if (GEngine != nullptr) GEngine->AddOnScreenDebugMessage(-1, 10, FColor::Red, TEXT("ObjectPoolSubsystem::CreateAllObjects() ABullet_Turret1 Class Info Is nullptr"));

	// Enemy_Range1 탄환
	if (Bullet_EnemyRange1Class != nullptr)
	{
		for (int i = 0; i < 30; i++)
		{
			ABullet_Enemy_Range1* tmpBullet = GetWorld()->SpawnActor<ABullet_Enemy_Range1>(Bullet_EnemyRange1Class, FVector(0.0f, 0.0f, 0.0f), FRotator::ZeroRotator);
			if (IsValid(tmpBullet))
			{
				tmpBullet->SetActive(false, FName("NoCollision"));

				arr_BulletEnemyRange1.Add(tmpBullet);
			}
		}
	}
	else if (GEngine != nullptr) GEngine->AddOnScreenDebugMessage(-1, 10, FColor::Red, TEXT("ObjectPoolSubsystem::CreateAllObjects() ABullet_Enemy_Range1 Class Info Is nullptr"));

	// Enemy_Homing 탄환
	if (Bullet_EnemyHomingClass != nullptr)
	{
		for (int i = 0; i < 100; i++)
		{
			ABullet_Enemy_Homing* tmpBullet = GetWorld()->SpawnActor<ABullet_Enemy_Homing>(Bullet_EnemyHomingClass, FVector(0.0f, 0.0f, 0.0f), FRotator::ZeroRotator);
			if (IsValid(tmpBullet))
			{
				tmpBullet->SetActive(false, FName("NoCollision"));

				arr_BulletEnemyHoming.Add(tmpBullet);
			}
		}
	}
	else if (GEngine != nullptr) GEngine->AddOnScreenDebugMessage(-1, 10, FColor::Red, TEXT("ObjectPoolSubsystem::CreateAllObjects() ABullet_Enemy_Homing Class Info Is nullptr"));

	// Enemy_AOERing 탄환
	if (Bullet_EnemyAOERingClass != nullptr)
	{
		for (int i = 0; i < 5; i++)
		{
			ABullet_Enemy_AOERing* tmpBullet = GetWorld()->SpawnActor<ABullet_Enemy_AOERing>(Bullet_EnemyAOERingClass, FVector(0.0f, 0.0f, 0.0f), FRotator::ZeroRotator);
			if (IsValid(tmpBullet))
			{
				tmpBullet->SetActive(false, FName("NoCollision"));

				arr_BulletEnemyAOERing.Add(tmpBullet);
			}
		}
	}
	else if (GEngine != nullptr) GEngine->AddOnScreenDebugMessage(-1, 10, FColor::Red, TEXT("ObjectPoolSubsystem::CreateAllObjects() ABullet_Enemy_AOERing Class Info Is nullptr"));

	// Enemy_Siege1 탄환
	if (Bullet_EnemySiege1Class != nullptr)
	{
		for (int i = 0; i < 10; i++)
		{
			ABullet_Enemy_Siege1* tmpBullet = GetWorld()->SpawnActor<ABullet_Enemy_Siege1>(Bullet_EnemySiege1Class, FVector(0.0f, 0.0f, 0.0f), FRotator::ZeroRotator);
			if (IsValid(tmpBullet))
			{
				tmpBullet->SetActive(false, FName("NoCollision"));

				arr_BulletEnemySiege1.Add(tmpBullet);
			}
		}
	}
	else if (GEngine != nullptr) GEngine->AddOnScreenDebugMessage(-1, 10, FColor::Red, TEXT("ObjectPoolSubsystem::CreateAllObjects() ABullet_Enemy_Siege1 Class Info Is nullptr"));


	//// 몬스터들
	// Enemy_Turret1
	if (Character_EnemyTurret1Class != nullptr)
	{
		for (int i = 0; i < 5; i++)
		{
			AEnemy_Turret1* tmpMonster = GetWorld()->SpawnActor<AEnemy_Turret1>(Character_EnemyTurret1Class, FVector(0.0f, 0.0f, 0.0f), FRotator::ZeroRotator);
			if (IsValid(tmpMonster))
			{
				tmpMonster->SetActive(false);

				arr_EnemyTurret1.Add(tmpMonster);
			}
		}
	}
	else if (GEngine != nullptr) GEngine->AddOnScreenDebugMessage(-1, 10, FColor::Red, TEXT("ObjectPoolSubsystem::CreateAllObjects() Character_EnemyTurret1Class Info Is nullptr"));

	// Enemy_Range1
	if (Character_EnemyRange1Class != nullptr)
	{
		for (int i = 0; i < 5; i++)
		{
			AEnemy_Range1* tmpMonster = GetWorld()->SpawnActor<AEnemy_Range1>(Character_EnemyRange1Class, FVector(0.0f, 0.0f, 0.0f), FRotator::ZeroRotator);
			if (IsValid(tmpMonster))
			{
				tmpMonster->SetActive(false);

				arr_EnemyRange1.Add(tmpMonster);
			}
		}
	}
	else if (GEngine != nullptr) GEngine->AddOnScreenDebugMessage(-1, 10, FColor::Red, TEXT("ObjectPoolSubsystem::CreateAllObjects() Character_EnemyRange1Class Info Is nullptr"));

	// Enemy_Melee1
	if (Character_EnemyMelee1Class != nullptr)
	{
		for (int i = 0; i < 5; i++)
		{
			AEnemy_Melee1* tmpMonster = GetWorld()->SpawnActor<AEnemy_Melee1>(Character_EnemyMelee1Class, FVector(0.0f, 0.0f, 0.0f), FRotator::ZeroRotator);
			if (IsValid(tmpMonster))
			{
				tmpMonster->SetActive(false);

				arr_EnemyMelee1.Add(tmpMonster);
			}
		}
	}
	else if (GEngine != nullptr) GEngine->AddOnScreenDebugMessage(-1, 10, FColor::Red, TEXT("ObjectPoolSubsystem::CreateAllObjects() Character_EnemyMelee1Class Info Is nullptr"));

	// Enemy_Siege1
	if (Character_EnemySiege1Class != nullptr)
	{
		for (int i = 0; i < 5; i++)
		{
			AEnemy_Siege1* tmpMonster = GetWorld()->SpawnActor<AEnemy_Siege1>(Character_EnemySiege1Class, FVector(0.0f, 0.0f, 0.0f), FRotator::ZeroRotator);
			if (IsValid(tmpMonster))
			{
				tmpMonster->SetActive(false);

				arr_EnemySiege1.Add(tmpMonster);
			}
		}
	}
	else if (GEngine != nullptr) GEngine->AddOnScreenDebugMessage(-1, 10, FColor::Red, TEXT("ObjectPoolSubsystem::CreateAllObjects() Character_EnemySiege1Class Info Is nullptr"));

	// Enemy_SuicideBomber
	if (Character_EnemySuicideBomberClass != nullptr)
	{
		for (int i = 0; i < 5; i++)
		{
			AEnemy_SuicideBomber* tmpMonster = GetWorld()->SpawnActor<AEnemy_SuicideBomber>(Character_EnemySuicideBomberClass, FVector(0.0f, 0.0f, 0.0f), FRotator::ZeroRotator);
			if (IsValid(tmpMonster))
			{
				tmpMonster->SetActive(false);

				arr_EnemySuicideBomber.Add(tmpMonster);
			}
		}
	}
	else if (GEngine != nullptr) GEngine->AddOnScreenDebugMessage(-1, 10, FColor::Red, TEXT("ObjectPoolSubsystem::CreateAllObjects() Character_EnemySuicideBomber1Class Info Is nullptr"));


	// 대미지 인디케이터 액터
	if (DamageIndicatorClass != nullptr)
	{
		for (int i = 0; i < 50; i++)
		{
			ADamageIndicator* tmpDamageIndicator = GetWorld()->SpawnActor<ADamageIndicator>(DamageIndicatorClass, FVector(0.0f, 0.0f, 0.0f), FRotator::ZeroRotator);
			if (IsValid(tmpDamageIndicator))
			{
				tmpDamageIndicator->SetActive(false);

				arr_DamageIndicator.Add(tmpDamageIndicator);
			}
		}
	}
	else if (GEngine != nullptr) GEngine->AddOnScreenDebugMessage(-1, 10, FColor::Red, TEXT("ObjectPoolSubsystem::CreateAllObjects() Character_EnemySuicideBomber1Class Info Is nullptr"));


	// 몬스터가 드랍하는 점수 액터
	if (MonsterDropScoreActorClass != nullptr)
	{
		for (int i = 0; i < 15; i++)
		{
			AMonsterDropScoreActor* tmpScoreActor = GetWorld()->SpawnActor<AMonsterDropScoreActor>(MonsterDropScoreActorClass, FVector::ZeroVector, FRotator::ZeroRotator);
			if (IsValid(tmpScoreActor))
			{
				tmpScoreActor->SetActive(false, FName("NoCollision"), FName("NoCollision"));

				arr_MonsterDropScoreActor.Add(tmpScoreActor);
			}
		}
	}
}

void UObjectPoolSubsystem::ClearAllArr()
{
	arr_BulletTest.Empty();
	arr_BulletRifle.Empty();
	arr_BulletShotgun.Empty();
	arr_BulletBoss.Empty();
	arr_BulletTurret1.Empty();
	arr_BulletEnemyRange1.Empty();
	arr_BulletEnemyHoming.Empty();
	arr_BulletEnemyAOERing.Empty();
	arr_BulletEnemySiege1.Empty();

	arr_EnemyRange1.Empty();
	arr_EnemySiege1.Empty();
	arr_EnemyMelee1.Empty();
	arr_EnemyTurret1.Empty();
	arr_EnemySuicideBomber.Empty();

	arr_DamageIndicator.Empty();
}

void UObjectPoolSubsystem::StopBullets(ESTOPBULLETTYPE _StopType)
{
	// 모든 탄환 정지(플레이어 탄환 포함해서)
	if (_StopType == ESTOPBULLETTYPE::STOPALLBULLETSINCLUDEPLAYERS)
	{
		for (int i = 0; i < arr_BulletRifle.Num(); i++)
		{
			if((IsValid(arr_BulletRifle[i]) != true)) continue;

			if (arr_BulletRifle[i]->GetIsActive() == true)
			{
				arr_BulletRifle[i]->SetActive(false, FName("NoCollision"));
			}
		}

		for (int i = 0; i < arr_BulletShotgun.Num(); i++)
		{
			if ((IsValid(arr_BulletShotgun[i]) != true)) continue;

			if (arr_BulletShotgun[i]->GetIsActive() == true)
			{
				arr_BulletShotgun[i]->SetActive(false, FName("NoCollision"));
			}
		}

		for (int i = 0; i < arr_BulletBoss.Num(); i++)
		{
			if ((IsValid(arr_BulletBoss[i]) != true)) continue;

			if (arr_BulletBoss[i]->GetIsActive() == true)
			{
				arr_BulletBoss[i]->SetActive(false, FName("NoCollision"));
			}
		}

		for (int i = 0; i < arr_BulletTurret1.Num(); i++)
		{
			if ((IsValid(arr_BulletTurret1[i]) != true)) continue;

			if (arr_BulletTurret1[i]->GetIsActive() == true)
			{
				arr_BulletTurret1[i]->SetActive(false, FName("NoCollision"));
			}
		}

		for (int i = 0; i < arr_BulletEnemyRange1.Num(); i++)
		{
			if ((IsValid(arr_BulletEnemyRange1[i]) != true)) continue;

			if (arr_BulletEnemyRange1[i]->GetIsActive() == true)
			{
				arr_BulletEnemyRange1[i]->SetActive(false, FName("NoCollision"));
			}
		}

		for (int i = 0; i < arr_BulletEnemyHoming.Num(); i++)
		{
			if ((IsValid(arr_BulletEnemyHoming[i]) != true)) continue;

			if (arr_BulletEnemyHoming[i]->GetIsActive() == true)
			{
				arr_BulletEnemyHoming[i]->SetActive(false, FName("NoCollision"));
			}
		}

		for (int i = 0; i < arr_BulletEnemyAOERing.Num(); i++)
		{
			if ((IsValid(arr_BulletEnemyAOERing[i]) != true)) continue;

			if (arr_BulletEnemyAOERing[i]->GetIsActive() == true)
			{
				arr_BulletEnemyAOERing[i]->SetActive(false, FName("NoCollision"));
			}
		}

		for (int i = 0; i < arr_BulletEnemySiege1.Num(); i++)
		{
			if ((IsValid(arr_BulletEnemySiege1[i]) != true)) continue;

			if (arr_BulletEnemySiege1[i]->GetIsActive() == true)
			{
				arr_BulletEnemySiege1[i]->SetActive(false, FName("NoCollision"));
			}
		}
	}
	else if (_StopType == ESTOPBULLETTYPE::STOPALLBOSSBULLETS)
	{
		for (int i = 0; i < arr_BulletBoss.Num(); i++)
		{
			if ((IsValid(arr_BulletBoss[i]) != true)) continue;

			if (arr_BulletBoss[i]->GetIsActive() == true)
			{
				arr_BulletBoss[i]->SetActive(false, FName("NoCollision"));
			}
		}
	}
	else if(_StopType == ESTOPBULLETTYPE::STOPALLENEMYBULLETS)
	{
		for (int i = 0; i < arr_BulletBoss.Num(); i++)
		{
			if ((IsValid(arr_BulletBoss[i]) != true)) continue;

			if (arr_BulletBoss[i]->GetIsActive() == true)
			{
				arr_BulletBoss[i]->SetActive(false, FName("NoCollision"));
			}
		}

		for (int i = 0; i < arr_BulletTurret1.Num(); i++)
		{
			if ((IsValid(arr_BulletTurret1[i]) != true)) continue;

			if (arr_BulletTurret1[i]->GetIsActive() == true)
			{
				arr_BulletTurret1[i]->SetActive(false, FName("NoCollision"));
			}
		}

		for (int i = 0; i < arr_BulletEnemyRange1.Num(); i++)
		{
			if ((IsValid(arr_BulletEnemyRange1[i]) != true)) continue;

			if (arr_BulletEnemyRange1[i]->GetIsActive() == true)
			{
				arr_BulletEnemyRange1[i]->SetActive(false, FName("NoCollision"));
			}
		}

		for (int i = 0; i < arr_BulletEnemyHoming.Num(); i++)
		{
			if ((IsValid(arr_BulletEnemyHoming[i]) != true)) continue;

			if (arr_BulletEnemyHoming[i]->GetIsActive() == true)
			{
				arr_BulletEnemyHoming[i]->SetActive(false, FName("NoCollision"));
			}
		}

		for (int i = 0; i < arr_BulletEnemyAOERing.Num(); i++)
		{
			if ((IsValid(arr_BulletEnemyAOERing[i]) != true)) continue;

			if (arr_BulletEnemyAOERing[i]->GetIsActive() == true)
			{
				arr_BulletEnemyAOERing[i]->SetActive(false, FName("NoCollision"));
			}
		}

		for (int i = 0; i < arr_BulletEnemySiege1.Num(); i++)
		{
			if ((IsValid(arr_BulletEnemySiege1[i]) != true)) continue;

			if (arr_BulletEnemySiege1[i]->GetIsActive() == true)
			{
				arr_BulletEnemySiege1[i]->SetActive(false, FName("NoCollision"));
			}
		}
	}
	else if (_StopType == ESTOPBULLETTYPE::STOPALLPLAYERBULLETS)
	{
		for (int i = 0; i < arr_BulletRifle.Num(); i++)
		{
			if ((IsValid(arr_BulletRifle[i]) != true)) continue;

			if (arr_BulletRifle[i]->GetIsActive() == true)
			{
				arr_BulletRifle[i]->SetActive(false, FName("NoCollision"));
			}
		}

		for (int i = 0; i < arr_BulletShotgun.Num(); i++)
		{
			if ((IsValid(arr_BulletShotgun[i]) != true)) continue;

			if (arr_BulletShotgun[i]->GetIsActive() == true)
			{
				arr_BulletShotgun[i]->SetActive(false, FName("NoCollision"));
			}
		}
	}
}

ABullet_Test* UObjectPoolSubsystem::GetBulletTest()
{
	bool NoRemainToUse = false; // 사용가능한 탄환이 정말 하나도 없는지 판별


	for (int i = 0; i < arr_BulletTest.Num(); i++)
	{
		// 이미 사용중인 탄환이면 continue;
		if (IsValid(arr_BulletTest[i]))
		{
			if (arr_BulletTest[i]->GetIsActive() == true) continue;
			else return arr_BulletTest[i];
		}
	}

	// 사용 가능한 탄환이 배열에 없음
	NoRemainToUse = true;

	// 사용 가능한 탄환이 없으면 만들어주고 해당 탄환을 넘김
	if (NoRemainToUse == true)
	{
		ABullet_Test* tmpBullet = GetWorld()->SpawnActor<ABullet_Test>(Bullet_TestClass, FVector(0.0f, 0.0f, 0.0f), FRotator::ZeroRotator);
		if (IsValid(tmpBullet))
		{
			tmpBullet->SetActorTickEnabled(false);
			tmpBullet->SetActive(false, FName("NoCollision"));

			arr_BulletTest.Add(tmpBullet);
			if (GEngine != nullptr) GEngine->AddOnScreenDebugMessage(-1, 1, FColor::Red, TEXT("ObjectPoolSubsystem::GetBulletTest(): New Bullet_Test Create!"));

			return tmpBullet;
		}
	}


	// 여기까지 왔으면 문제 있음.
	if (GEngine != nullptr) GEngine->AddOnScreenDebugMessage(-1, 3, FColor::Red, TEXT("ObjectPoolSubsystem::GetBulletTest() Something Wrong!"));
	return nullptr;
}

ABullet_Rifle* UObjectPoolSubsystem::GetBulletRifle()
{
	bool NoRemainToUse = false; // 사용가능한 탄환이 정말 하나도 없는지 판별


	for (int i = 0; i < arr_BulletRifle.Num(); i++)
	{
		// 이미 사용중인 탄환이면 continue;
		if (IsValid(arr_BulletRifle[i]))
		{
			if (arr_BulletRifle[i]->GetIsActive() == true) continue;
			else return arr_BulletRifle[i];
		}
	}

	// 사용 가능한 탄환이 배열에 없음
	NoRemainToUse = true;

	// 사용 가능한 탄환이 없으면 만들어주고 해당 탄환을 넘김
	if (NoRemainToUse == true)
	{
		ABullet_Rifle* tmpBullet = GetWorld()->SpawnActor<ABullet_Rifle>(Bullet_RifleClass, FVector(0.0f, 0.0f, 0.0f), FRotator::ZeroRotator);
		if (IsValid(tmpBullet))
		{
			tmpBullet->SetActorTickEnabled(false);
			tmpBullet->SetActive(false, FName("NoCollision"));

			arr_BulletRifle.Add(tmpBullet);
			if (GEngine != nullptr) GEngine->AddOnScreenDebugMessage(-1, 1, FColor::Red, TEXT("ObjectPoolSubsystem::GetBulletRifle(): New Bullet_Rifle Create!"));

			return tmpBullet;
		}
	}


	// 여기까지 왔으면 문제 있음.
	if (GEngine != nullptr) GEngine->AddOnScreenDebugMessage(-1, 3, FColor::Red, TEXT("ObjectPoolSubsystem::GetBulletRifle() Something Wrong!"));
	return nullptr;
}

ABullet_Shotgun* UObjectPoolSubsystem::GetBulletShotgun()
{
	bool NoRemainToUse = false; // 사용가능한 탄환이 정말 하나도 없는지 판별


	for (int i = 0; i < arr_BulletShotgun.Num(); i++)
	{
		// 이미 사용중인 탄환이면 continue;
		if (IsValid(arr_BulletShotgun[i]))
		{
			if (arr_BulletShotgun[i]->GetIsActive() == true) continue;
			else return arr_BulletShotgun[i];
		}
	}

	// 사용 가능한 탄환이 배열에 없음
	NoRemainToUse = true;

	// 사용 가능한 탄환이 없으면 만들어주고 해당 탄환을 넘김
	if (NoRemainToUse == true)
	{
		ABullet_Shotgun* tmpBullet = GetWorld()->SpawnActor<ABullet_Shotgun>(Bullet_ShotgunClass, FVector(0.0f, 0.0f, 0.0f), FRotator::ZeroRotator);
		if (IsValid(tmpBullet))
		{
			tmpBullet->SetActorTickEnabled(false);
			tmpBullet->SetActive(false, FName("NoCollision"));

			arr_BulletShotgun.Add(tmpBullet);
			if (GEngine != nullptr) GEngine->AddOnScreenDebugMessage(-1, 1, FColor::Red, TEXT("ObjectPoolSubsystem::GetBulletShotgun(): New Bullet_Rifle Create!"));

			return tmpBullet;
		}
	}


	// 여기까지 왔으면 문제 있음.
	if (GEngine != nullptr) GEngine->AddOnScreenDebugMessage(-1, 3, FColor::Red, TEXT("ObjectPoolSubsystem::GetBulletShotgun() Something Wrong!"));
	return nullptr;
}

ABullet_Boss* UObjectPoolSubsystem::GetBulletBoss()
{
	bool NoRemainToUse = false; // 사용가능한 탄환이 정말 하나도 없는지 판별


	for (int i = 0; i < arr_BulletBoss.Num(); i++)
	{
		// 이미 사용중인 탄환이면 continue;
		if (IsValid(arr_BulletBoss[i]))
		{
			if (arr_BulletBoss[i]->GetIsActive() == true) continue;
			else return arr_BulletBoss[i];
		}
	}

	// 사용 가능한 탄환이 배열에 없음
	NoRemainToUse = true;

	// 사용 가능한 탄환이 없으면 만들어주고 해당 탄환을 넘김
	if (NoRemainToUse == true)
	{
		ABullet_Boss* tmpBullet = GetWorld()->SpawnActor<ABullet_Boss>(Bullet_BossClass, FVector(0.0f, 0.0f, 0.0f), FRotator::ZeroRotator);
		if (IsValid(tmpBullet))
		{
			tmpBullet->SetActorTickEnabled(false);
			tmpBullet->SetActive(false, FName("NoCollision"));

			arr_BulletBoss.Add(tmpBullet);
			if (GEngine != nullptr) GEngine->AddOnScreenDebugMessage(-1, 1, FColor::Red, TEXT("ObjectPoolSubsystem::GetBulletBoss(): New Bullet_Boss Create!"));

			return tmpBullet;
		}
	}


	// 여기까지 왔으면 문제 있음.
	if (GEngine != nullptr) GEngine->AddOnScreenDebugMessage(-1, 3, FColor::Red, TEXT("ObjectPoolSubsystem::GetBulletBoss() Something Wrong!"));
	return nullptr;
}

ABullet_Turret1* UObjectPoolSubsystem::GetBulletTurret1()
{
	bool NoRemainToUse = false; // 사용가능한 탄환이 정말 하나도 없는지 판별


	for (int i = 0; i < arr_BulletTurret1.Num(); i++)
	{
		// 이미 사용중인 탄환이면 continue;
		if (IsValid(arr_BulletTurret1[i]))
		{
			if (arr_BulletTurret1[i]->GetIsActive() == true) continue;
			else return arr_BulletTurret1[i];
		}
	}

	// 사용 가능한 탄환이 배열에 없음
	NoRemainToUse = true;

	// 사용 가능한 탄환이 없으면 만들어주고 해당 탄환을 넘김
	if (NoRemainToUse == true)
	{
		ABullet_Turret1* tmpBullet = GetWorld()->SpawnActor<ABullet_Turret1>(Bullet_Turret1Class, FVector(0.0f, 0.0f, 0.0f), FRotator::ZeroRotator);
		if (IsValid(tmpBullet))
		{
			tmpBullet->SetActorTickEnabled(false);
			tmpBullet->SetActive(false, FName("NoCollision"));

			arr_BulletTurret1.Add(tmpBullet);
			if (GEngine != nullptr) GEngine->AddOnScreenDebugMessage(-1, 1, FColor::Red, TEXT("ObjectPoolSubsystem::GetBulletTurret1(): New Bullet_Turret1 Create!"));

			return tmpBullet;
		}
	}


	// 여기까지 왔으면 문제 있음.
	if (GEngine != nullptr) GEngine->AddOnScreenDebugMessage(-1, 3, FColor::Red, TEXT("ObjectPoolSubsystem::GetBulletTurret1() Something Wrong!"));
	return nullptr;
}

ABullet_Enemy_Range1* UObjectPoolSubsystem::GetBulletEnemyRange1()
{
	bool NoRemainToUse = false; // 사용가능한 탄환이 정말 하나도 없는지 판별


	for (int i = 0; i < arr_BulletEnemyRange1.Num(); i++)
	{
		// 이미 사용중인 탄환이면 continue;
		if (IsValid(arr_BulletEnemyRange1[i]))
		{
			if (arr_BulletEnemyRange1[i]->GetIsActive() == true) continue;
			else return arr_BulletEnemyRange1[i];
		}
	}

	// 사용 가능한 탄환이 배열에 없음
	NoRemainToUse = true;

	// 사용 가능한 탄환이 없으면 만들어주고 해당 탄환을 넘김
	if (NoRemainToUse == true)
	{
		ABullet_Enemy_Range1* tmpBullet = GetWorld()->SpawnActor<ABullet_Enemy_Range1>(Bullet_EnemyRange1Class, FVector(0.0f, 0.0f, 0.0f), FRotator::ZeroRotator);
		if (IsValid(tmpBullet))
		{
			tmpBullet->SetActorTickEnabled(false);
			tmpBullet->SetActive(false, FName("NoCollision"));

			arr_BulletEnemyRange1.Add(tmpBullet);
			if (GEngine != nullptr) GEngine->AddOnScreenDebugMessage(-1, 1, FColor::Red, TEXT("ObjectPoolSubsystem::GetBulletEnemyRange1(): New Bullet_Enemy_Range1 Create!"));

			return tmpBullet;
		}
	}


	// 여기까지 왔으면 문제 있음.
	if (GEngine != nullptr) GEngine->AddOnScreenDebugMessage(-1, 3, FColor::Red, TEXT("ObjectPoolSubsystem::GetBulletEnemyRange1() Something Wrong!"));
	return nullptr;
}

ABullet_Enemy_Homing* UObjectPoolSubsystem::GetBulletEnemyHoming()
{
	bool NoRemainToUse = false; // 사용가능한 탄환이 정말 하나도 없는지 판별


	for (int i = 0; i < arr_BulletEnemyHoming.Num(); i++)
	{
		// 이미 사용중인 탄환이면 continue;
		if (IsValid(arr_BulletEnemyHoming[i]))
		{
			if (arr_BulletEnemyHoming[i]->GetIsActive() == true) continue;
			else return arr_BulletEnemyHoming[i];
		}
	}

	// 사용 가능한 탄환이 배열에 없음
	NoRemainToUse = true;

	// 사용 가능한 탄환이 없으면 만들어주고 해당 탄환을 넘김
	if (NoRemainToUse == true)
	{
		ABullet_Enemy_Homing* tmpBullet = GetWorld()->SpawnActor<ABullet_Enemy_Homing>(Bullet_EnemyHomingClass, FVector(0.0f, 0.0f, 0.0f), FRotator::ZeroRotator);
		if (IsValid(tmpBullet))
		{
			tmpBullet->SetActorTickEnabled(false);
			tmpBullet->SetActive(false, FName("NoCollision"));

			arr_BulletEnemyHoming.Add(tmpBullet);
			if (GEngine != nullptr) GEngine->AddOnScreenDebugMessage(-1, 1, FColor::Red, TEXT("ObjectPoolSubsystem::GetBulletEnemyHoming(): New Bullet_Enemy_Homing Create!"));

			return tmpBullet;
		}
	}


	// 여기까지 왔으면 문제 있음.
	if (GEngine != nullptr) GEngine->AddOnScreenDebugMessage(-1, 3, FColor::Red, TEXT("ObjectPoolSubsystem::GetBulletEnemyHoming() Something Wrong!"));
	return nullptr;
}

ABullet_Enemy_AOERing* UObjectPoolSubsystem::GetBulletEnemyAOERing()
{
	bool NoRemainToUse = false; // 사용가능한 탄환이 정말 하나도 없는지 판별


	for (int i = 0; i < arr_BulletEnemyAOERing.Num(); i++)
	{
		// 이미 사용중인 탄환이면 continue;
		if (IsValid(arr_BulletEnemyAOERing[i]))
		{
			if (arr_BulletEnemyAOERing[i]->GetIsActive() == true) continue;
			else return arr_BulletEnemyAOERing[i];
		}
	}

	// 사용 가능한 탄환이 배열에 없음
	NoRemainToUse = true;

	// 사용 가능한 탄환이 없으면 만들어주고 해당 탄환을 넘김
	if (NoRemainToUse == true)
	{
		ABullet_Enemy_AOERing* tmpBullet = GetWorld()->SpawnActor<ABullet_Enemy_AOERing>(Bullet_EnemyAOERingClass, FVector(0.0f, 0.0f, 0.0f), FRotator::ZeroRotator);
		if (IsValid(tmpBullet))
		{
			tmpBullet->SetActorTickEnabled(false);
			tmpBullet->SetActive(false, FName("NoCollision"));

			arr_BulletEnemyAOERing.Add(tmpBullet);
			if (GEngine != nullptr) GEngine->AddOnScreenDebugMessage(-1, 1, FColor::Red, TEXT("ObjectPoolSubsystem::GetBulletEnemyAOERing(): New Bullet_Enemy_AOERing Create!"));

			return tmpBullet;
		}
	}


	// 여기까지 왔으면 문제 있음.
	if (GEngine != nullptr) GEngine->AddOnScreenDebugMessage(-1, 3, FColor::Red, TEXT("ObjectPoolSubsystem::GetBulletEnemyAOERing() Something Wrong!"));
	return nullptr;
}

ABullet_Enemy_Siege1* UObjectPoolSubsystem::GetBulletEnemySiege1()
{
	bool NoRemainToUse = false; // 사용가능한 탄환이 정말 하나도 없는지 판별


	for (int i = 0; i < arr_BulletEnemySiege1.Num(); i++)
	{
		// 이미 사용중인 탄환이면 continue;
		if (IsValid(arr_BulletEnemySiege1[i]))
		{
			if (arr_BulletEnemySiege1[i]->GetIsActive() == true) continue;
			else return arr_BulletEnemySiege1[i];
		}
	}

	// 사용 가능한 탄환이 배열에 없음
	NoRemainToUse = true;

	// 사용 가능한 탄환이 없으면 만들어주고 해당 탄환을 넘김
	if (NoRemainToUse == true)
	{
		ABullet_Enemy_Siege1* tmpBullet = GetWorld()->SpawnActor<ABullet_Enemy_Siege1>(Bullet_EnemySiege1Class, FVector(0.0f, 0.0f, 0.0f), FRotator::ZeroRotator);
		if (IsValid(tmpBullet))
		{
			tmpBullet->SetActorTickEnabled(false);
			tmpBullet->SetActive(false, FName("NoCollision"));

			arr_BulletEnemySiege1.Add(tmpBullet);
			if (GEngine != nullptr) GEngine->AddOnScreenDebugMessage(-1, 1, FColor::Red, TEXT("ObjectPoolSubsystem::GetBulletEnemySiege1(): New Bullet_Enemy_Homing Create!"));

			return tmpBullet;
		}
	}


	// 여기까지 왔으면 문제 있음.
	if (GEngine != nullptr) GEngine->AddOnScreenDebugMessage(-1, 3, FColor::Red, TEXT("ObjectPoolSubsystem::GetBulletEnemySiege1() Something Wrong!"));
	return nullptr;
}

AEnemy_Turret1* UObjectPoolSubsystem::GetEnemyTurret1()
{
	bool NoRemainToUse = false; // 사용가능한 몬스터가 정말 하나도 없는지 판별


	for (int i = 0; i < arr_EnemyTurret1.Num(); i++)
	{
		// 이미 사용중인 몬스터면 continue;
		if (IsValid(arr_EnemyTurret1[i]))
		{
			if (arr_EnemyTurret1[i]->GetIsActive() == true) continue;
			else return arr_EnemyTurret1[i];
		}
	}

	// 사용 가능한 몬스터가 배열에 없음
	NoRemainToUse = true;

	// 사용 가능한 몬스터가 없으면 만들어주고 해당 몬스터를 넘김
	if (NoRemainToUse == true)
	{
		AEnemy_Turret1* tmpMonster = GetWorld()->SpawnActor<AEnemy_Turret1>(Character_EnemyTurret1Class, FVector(0.0f, 0.0f, 0.0f), FRotator::ZeroRotator);
		if (IsValid(tmpMonster))
		{
			tmpMonster->SetActorTickEnabled(false);
			tmpMonster->SetActive(false);

			arr_EnemyTurret1.Add(tmpMonster);
			if (GEngine != nullptr) GEngine->AddOnScreenDebugMessage(-1, 1, FColor::Red, TEXT("ObjectPoolSubsystem::GetEnemyTurret1(): New Enemy_Turret1 Create!"));

			return tmpMonster;
		}
	}


	// 여기까지 왔으면 문제 있음.
	if (GEngine != nullptr) GEngine->AddOnScreenDebugMessage(-1, 3, FColor::Red, TEXT("ObjectPoolSubsystem::GetEnemyTurret1() Something Wrong!"));
	return nullptr;
}

AEnemy_Melee1* UObjectPoolSubsystem::GetEnemyMelee1()
{
	bool NoRemainToUse = false; // 사용가능한 몬스터가 정말 하나도 없는지 판별


	for (int i = 0; i < arr_EnemyMelee1.Num(); i++)
	{
		// 이미 사용중인 몬스터면 continue;
		if (IsValid(arr_EnemyMelee1[i]))
		{
			if (arr_EnemyMelee1[i]->GetIsActive() == true) continue;
			else return arr_EnemyMelee1[i];
		}
	}

	// 사용 가능한 몬스터가 배열에 없음
	NoRemainToUse = true;

	// 사용 가능한 몬스터가 없으면 만들어주고 해당 몬스터를 넘김
	if (NoRemainToUse == true)
	{
		AEnemy_Melee1* tmpMonster = GetWorld()->SpawnActor<AEnemy_Melee1>(Character_EnemyMelee1Class, FVector(0.0f, 0.0f, 0.0f), FRotator::ZeroRotator);
		if (IsValid(tmpMonster))
		{
			tmpMonster->SetActorTickEnabled(false);
			tmpMonster->SetActive(false);

			arr_EnemyMelee1.Add(tmpMonster);
			if (GEngine != nullptr) GEngine->AddOnScreenDebugMessage(-1, 1, FColor::Red, TEXT("ObjectPoolSubsystem::GetEnemyMelee1(): New Enemy_Melee1 Create!"));

			return tmpMonster;
		}
	}


	// 여기까지 왔으면 문제 있음.
	if (GEngine != nullptr) GEngine->AddOnScreenDebugMessage(-1, 3, FColor::Red, TEXT("ObjectPoolSubsystem::GetEnemyMelee1() Something Wrong!"));
	return nullptr;
}

AEnemy_Range1* UObjectPoolSubsystem::GetEnemyRange1()
{
	bool NoRemainToUse = false; // 사용가능한 몬스터가 정말 하나도 없는지 판별


	for (int i = 0; i < arr_EnemyRange1.Num(); i++)
	{
		// 이미 사용중인 몬스터면 continue;
		if (IsValid(arr_EnemyRange1[i]))
		{
			if (arr_EnemyRange1[i]->GetIsActive() == true) continue;
			else return arr_EnemyRange1[i];
		}
	}

	// 사용 가능한 몬스터가 배열에 없음
	NoRemainToUse = true;

	// 사용 가능한 몬스터가 없으면 만들어주고 해당 몬스터를 넘김
	if (NoRemainToUse == true)
	{
		AEnemy_Range1* tmpMonster = GetWorld()->SpawnActor<AEnemy_Range1>(Character_EnemyRange1Class, FVector(0.0f, 0.0f, 0.0f), FRotator::ZeroRotator);
		if (IsValid(tmpMonster))
		{
			tmpMonster->SetActorTickEnabled(false);
			tmpMonster->SetActive(false);

			arr_EnemyRange1.Add(tmpMonster);
			if (GEngine != nullptr) GEngine->AddOnScreenDebugMessage(-1, 1, FColor::Red, TEXT("ObjectPoolSubsystem::GetEnemyRange1(): New Enemy_Range1 Create!"));

			return tmpMonster;
		}
	}


	// 여기까지 왔으면 문제 있음.
	if (GEngine != nullptr) GEngine->AddOnScreenDebugMessage(-1, 3, FColor::Red, TEXT("ObjectPoolSubsystem::GetEnemyRange1() Something Wrong!"));
	return nullptr;
}

AEnemy_Siege1* UObjectPoolSubsystem::GetEnemySiege1()
{
	bool NoRemainToUse = false; // 사용가능한 몬스터가 정말 하나도 없는지 판별


	for (int i = 0; i < arr_EnemySiege1.Num(); i++)
	{
		// 이미 사용중인 몬스터면 continue;
		if (IsValid(arr_EnemySiege1[i]))
		{
			if (arr_EnemySiege1[i]->GetIsActive() == true) continue;
			else return arr_EnemySiege1[i];
		}
	}

	// 사용 가능한 몬스터가 배열에 없음
	NoRemainToUse = true;

	// 사용 가능한 몬스터가 없으면 만들어주고 해당 몬스터를 넘김
	if (NoRemainToUse == true)
	{
		AEnemy_Siege1* tmpMonster = GetWorld()->SpawnActor<AEnemy_Siege1>(Character_EnemySiege1Class, FVector(0.0f, 0.0f, 0.0f), FRotator::ZeroRotator);
		if (IsValid(tmpMonster))
		{
			tmpMonster->SetActorTickEnabled(false);
			tmpMonster->SetActive(false);

			arr_EnemySiege1.Add(tmpMonster);
			if (GEngine != nullptr) GEngine->AddOnScreenDebugMessage(-1, 1, FColor::Red, TEXT("ObjectPoolSubsystem::GetEnemySiege1(): New Enemy_Siege1 Create!"));

			return tmpMonster;
		}
	}


	// 여기까지 왔으면 문제 있음.
	if (GEngine != nullptr) GEngine->AddOnScreenDebugMessage(-1, 3, FColor::Red, TEXT("ObjectPoolSubsystem::GetEnemySiege1() Something Wrong!"));
	return nullptr;
}

AEnemy_SuicideBomber* UObjectPoolSubsystem::GetEnemySuicideBomber()
{
	bool NoRemainToUse = false; // 사용가능한 몬스터가 정말 하나도 없는지 판별


	for (int i = 0; i < arr_EnemySuicideBomber.Num(); i++)
	{
		// 이미 사용중인 몬스터면 continue;
		if (IsValid(arr_EnemySuicideBomber[i]))
		{
			if (arr_EnemySuicideBomber[i]->GetIsActive() == true) continue;
			else return arr_EnemySuicideBomber[i];
		}
	}

	// 사용 가능한 몬스터가 배열에 없음
	NoRemainToUse = true;

	// 사용 가능한 몬스터가 없으면 만들어주고 해당 몬스터를 넘김
	if (NoRemainToUse == true)
	{
		AEnemy_SuicideBomber* tmpMonster = GetWorld()->SpawnActor<AEnemy_SuicideBomber>(Character_EnemySuicideBomberClass, FVector(0.0f, 0.0f, 0.0f), FRotator::ZeroRotator);
		if (IsValid(tmpMonster))
		{
			tmpMonster->SetActorTickEnabled(false);
			tmpMonster->SetActive(false);

			arr_EnemySuicideBomber.Add(tmpMonster);
			if (GEngine != nullptr) GEngine->AddOnScreenDebugMessage(-1, 1, FColor::Red, TEXT("ObjectPoolSubsystem::GetEnemySuicideBomber(): New Enemy_SuicideBomber Create!"));

			return tmpMonster;
		}
	}


	// 여기까지 왔으면 문제 있음.
	if (GEngine != nullptr) GEngine->AddOnScreenDebugMessage(-1, 3, FColor::Red, TEXT("ObjectPoolSubsystem::GetEnemySuicideBomber() Something Wrong!"));
	return nullptr;
}

ADamageIndicator* UObjectPoolSubsystem::GetDamageIndicator()
{
	bool NoRemainToUse = false;


	for (int i = 0; i < arr_DamageIndicator.Num(); i++)
	{
		if (IsValid(arr_DamageIndicator[i]))
		{
			if (arr_DamageIndicator[i]->GetIsActive() == true) continue;
			else return arr_DamageIndicator[i];
		}
	}

	NoRemainToUse = true;

	if (NoRemainToUse == true)
	{
		ADamageIndicator* tmpDamageIndicator = GetWorld()->SpawnActor<ADamageIndicator>(DamageIndicatorClass, FVector(0.0f, 0.0f, 0.0f), FRotator::ZeroRotator);
		if (IsValid(tmpDamageIndicator))
		{
			tmpDamageIndicator->SetActorTickEnabled(false);
			tmpDamageIndicator->SetActive(false);

			arr_DamageIndicator.Add(tmpDamageIndicator);
			if (GEngine != nullptr) GEngine->AddOnScreenDebugMessage(-1, 1, FColor::Red, TEXT("ObjectPoolSubsystem::GetDamageIndicator(): New DamageIndicator Create!"));

			return tmpDamageIndicator;
		}
	}


	// 여기까지 왔으면 문제 있음.
	if (GEngine != nullptr) GEngine->AddOnScreenDebugMessage(-1, 3, FColor::Red, TEXT("ObjectPoolSubsystem::GetDamageIndicator() Something Wrong!"));
	return nullptr;
}

AMonsterDropScoreActor* UObjectPoolSubsystem::GetMonsterDropScoreActor()
{	
	bool NoRemainToUse = false;

	for (int i = 0; i < arr_MonsterDropScoreActor.Num(); i++)
	{
		if (IsValid(arr_MonsterDropScoreActor[i]))
		{
			if (arr_MonsterDropScoreActor[i]->GetIsActive() == true) continue;
			else return arr_MonsterDropScoreActor[i];
		}
	}

	NoRemainToUse = true;

	if (NoRemainToUse == true)
	{
		AMonsterDropScoreActor* tmpScoreActor = GetWorld()->SpawnActor<AMonsterDropScoreActor>(MonsterDropScoreActorClass, FVector(0.0f, 0.0f, 0.0f), FRotator::ZeroRotator);
		if (IsValid(tmpScoreActor))
		{
			tmpScoreActor->SetActorTickEnabled(false);
			tmpScoreActor->SetActive(false, FName("NoCollision"), FName("NoCollision"));

			arr_MonsterDropScoreActor.Add(tmpScoreActor);
			if (GEngine != nullptr) GEngine->AddOnScreenDebugMessage(-1, 1, FColor::Red, TEXT("ObjectPoolSubsystem::GetMonsterDropScoreActor(): New MonsterDropScoreActor Create!"));

			return tmpScoreActor;
		}
	}


	// 여기까지 왔으면 문제 있음.
	if (GEngine != nullptr) GEngine->AddOnScreenDebugMessage(-1, 3, FColor::Red, TEXT("ObjectPoolSubsystem::GetMonsterDropScoreActor() Something Wrong!"));
	return nullptr;
}

AAllBulletBase* UObjectPoolSubsystem::GetBulletByClass(TSubclassOf<AAllBulletBase> _BulletClass)
{
	if (_BulletClass == nullptr)
	{
		return nullptr;
	}
	else if (_BulletClass == ABullet_Test::StaticClass())
	{
		return GetBulletTest();
	}
	else if (_BulletClass->IsChildOf(ABullet_Rifle::StaticClass()))
	{
		return GetBulletRifle();
	}
	else if (_BulletClass->IsChildOf(ABullet_Shotgun::StaticClass()))
	{
		return GetBulletShotgun();
	}
	else if (_BulletClass->IsChildOf(ABullet_Boss::StaticClass()))
	{
		return GetBulletBoss();
	}
	else if (_BulletClass->IsChildOf(ABullet_Turret1::StaticClass()))
	{
		return GetBulletTurret1();
	}
	else if (_BulletClass->IsChildOf(ABullet_Enemy_Range1::StaticClass()))
	{
		return GetBulletEnemyRange1();
	}
	else if (_BulletClass->IsChildOf(ABullet_Enemy_Homing::StaticClass()))
	{
		return GetBulletEnemyHoming();
	}
	else if (_BulletClass->IsChildOf(ABullet_Enemy_AOERing::StaticClass()))
	{
		return GetBulletEnemyAOERing();
	}
	else if (_BulletClass->IsChildOf(ABullet_Enemy_Siege1::StaticClass()))
	{
		return GetBulletEnemySiege1();
	}

	// 여기까지 왔으면 문제 있음.
	if (GEngine != nullptr) GEngine->AddOnScreenDebugMessage(-1, 3, FColor::Red, TEXT("ObjectPoolSubsystem::GetBulletByClass() Something Wrong!"));
	return nullptr;
}

AAllMonsterBase* UObjectPoolSubsystem::GetMonsterByClass(TSubclassOf<AAllMonsterBase> _MonsterClass)
{
	if (_MonsterClass == nullptr)
	{
		return nullptr;
	}
	else if(_MonsterClass->IsChildOf(AEnemy_Turret1::StaticClass()))
	{
		return GetEnemyTurret1();
	}
	else if (_MonsterClass->IsChildOf(AEnemy_Range1::StaticClass()))
	{
		return GetEnemyRange1();
	}
	else if (_MonsterClass->IsChildOf(AEnemy_Melee1::StaticClass()))
	{
		return GetEnemyMelee1();
	}
	else if (_MonsterClass->IsChildOf(AEnemy_SuicideBomber::StaticClass()))
	{
		return GetEnemySuicideBomber();
	}
	else if (_MonsterClass->IsChildOf(AEnemy_Siege1::StaticClass()))
	{
		return GetEnemySiege1();
	}


	// 여기까지 왔으면 문제 있음.
	if (GEngine != nullptr) GEngine->AddOnScreenDebugMessage(-1, 3, FColor::Red, TEXT("ObjectPoolSubsystem::GetMonsterByClass() Something Wrong!"));
	return nullptr;
}
