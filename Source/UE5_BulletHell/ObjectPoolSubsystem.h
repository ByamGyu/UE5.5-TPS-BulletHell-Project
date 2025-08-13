#pragma once

#include "EngineMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "define.h"
#include "ObjectPoolSubsystem.generated.h"



class AAllBulletBase;
class ABullet_Test;
class ABullet_Rifle;
class ABullet_Shotgun;

class ABullet_Boss;
class ABullet_Turret1;
class ABullet_Enemy_Range1;
class ABullet_Enemy_Homing;
class ABullet_Enemy_AOERing;
class ABullet_Enemy_Siege1;

class AAllMonsterBase;
class AEnemy_Range1;
class AEnemy_Turret1;
class AEnemy_Siege1;
class AEnemy_Melee1;
class AEnemy_SuicideBomber;

class ADamageIndicator;
class AMonsterDropScoreActor;



UCLASS()
class UE5_BULLETHELL_API UObjectPoolSubsystem : public UWorldSubsystem
{
	GENERATED_BODY()
	

public:
	UObjectPoolSubsystem();

	virtual bool ShouldCreateSubsystem(UObject* Outer) const { return true; }
	virtual void Initialize(FSubsystemCollectionBase& Collection) override; // 생성자 이후 실행
	virtual void PostInitialize() override;
	virtual void Deinitialize() override; // 소멸자 같은거

		
private:
	// 풀링할 탄환들 클래스
	UPROPERTY()
	TSubclassOf<ABullet_Test> Bullet_TestClass;
	UPROPERTY()
	TSubclassOf<ABullet_Rifle> Bullet_RifleClass;
	UPROPERTY()
	TSubclassOf<ABullet_Shotgun> Bullet_ShotgunClass;

	UPROPERTY()
	TSubclassOf<ABullet_Boss> Bullet_BossClass;
	UPROPERTY()
	TSubclassOf<ABullet_Turret1> Bullet_Turret1Class;
	UPROPERTY()
	TSubclassOf<ABullet_Enemy_Range1> Bullet_EnemyRange1Class;
	UPROPERTY()
	TSubclassOf<ABullet_Enemy_Homing> Bullet_EnemyHomingClass;
	UPROPERTY()
	TSubclassOf<ABullet_Enemy_AOERing> Bullet_EnemyAOERingClass;
	UPROPERTY()
	TSubclassOf<ABullet_Enemy_Siege1> Bullet_EnemySiege1Class;


	// 대미지 인디케이터
	UPROPERTY()
	TSubclassOf<ADamageIndicator> DamageIndicatorClass;


	// 몬스터가 드랍하는 점수 액터
	UPROPERTY()
	TSubclassOf<AMonsterDropScoreActor> MonsterDropScoreActorClass;


	// 풀링할 탄환들 배열
	UPROPERTY()
	TArray<ABullet_Test*> arr_BulletTest;
	UPROPERTY()
	TArray<ABullet_Rifle*> arr_BulletRifle;
	UPROPERTY()
	TArray<ABullet_Shotgun*> arr_BulletShotgun;

	UPROPERTY()
	TArray<ABullet_Boss*> arr_BulletBoss;
	UPROPERTY()
	TArray<ABullet_Turret1*> arr_BulletTurret1;
	UPROPERTY()
	TArray <ABullet_Enemy_Range1*> arr_BulletEnemyRange1;
	UPROPERTY()
	TArray <ABullet_Enemy_Homing*> arr_BulletEnemyHoming;
	UPROPERTY()
	TArray <ABullet_Enemy_AOERing*> arr_BulletEnemyAOERing;
	UPROPERTY()
	TArray <ABullet_Enemy_Siege1*> arr_BulletEnemySiege1;


	// 풀링할 캐릭터 (BP) 클래스 정보
	UPROPERTY()
	TSubclassOf <AEnemy_Range1> Character_EnemyRange1Class;
	UPROPERTY()
	TSubclassOf <AEnemy_Siege1> Character_EnemySiege1Class;
	UPROPERTY()
	TSubclassOf <AEnemy_Melee1> Character_EnemyMelee1Class;
	UPROPERTY()
	TSubclassOf <AEnemy_Turret1> Character_EnemyTurret1Class;
	UPROPERTY()
	TSubclassOf <AEnemy_SuicideBomber> Character_EnemySuicideBomberClass;

	UPROPERTY()
	TArray<AEnemy_Range1*> arr_EnemyRange1;
	UPROPERTY()
	TArray<AEnemy_Siege1*> arr_EnemySiege1;
	UPROPERTY()
	TArray<AEnemy_Melee1*> arr_EnemyMelee1;
	UPROPERTY()
	TArray<AEnemy_Turret1*> arr_EnemyTurret1;
	UPROPERTY()
	TArray<AEnemy_SuicideBomber*> arr_EnemySuicideBomber;


	UPROPERTY()
	TArray<ADamageIndicator*> arr_DamageIndicator;
	UPROPERTY()
	TArray<AMonsterDropScoreActor*> arr_MonsterDropScoreActor;


private:
	void OnWorldBeginPlayCall(); // 델리게이트 (월드가 로딩이 끝나고 딱 한번 호출)


public:
	void CreateAllObjects();
	void ClearAllArr();

	void StopBullets(ESTOPBULLETTYPE _StopType);

	UFUNCTION(BlueprintCallable, Category = "ObjectPoolSubsystem")
	AAllBulletBase* GetBulletByClass(TSubclassOf<AAllBulletBase> _BulletClass);	
	UFUNCTION(BlueprintCallable, Category = "ObjectPoolSubsystem")
	AAllMonsterBase* GetMonsterByClass(TSubclassOf<AAllMonsterBase> _MonsterClass);

	ABullet_Test* GetBulletTest();
	ABullet_Rifle* GetBulletRifle();
	ABullet_Shotgun* GetBulletShotgun();
	ABullet_Boss* GetBulletBoss();
	ABullet_Turret1* GetBulletTurret1();
	ABullet_Enemy_Range1* GetBulletEnemyRange1();
	ABullet_Enemy_Homing* GetBulletEnemyHoming();
	ABullet_Enemy_AOERing* GetBulletEnemyAOERing();
	ABullet_Enemy_Siege1* GetBulletEnemySiege1();

	AEnemy_Turret1* GetEnemyTurret1();
	AEnemy_Melee1* GetEnemyMelee1();
	AEnemy_Range1* GetEnemyRange1();
	AEnemy_Siege1* GetEnemySiege1();
	AEnemy_SuicideBomber* GetEnemySuicideBomber();

	ADamageIndicator* GetDamageIndicator();
	AMonsterDropScoreActor* GetMonsterDropScoreActor();
};
