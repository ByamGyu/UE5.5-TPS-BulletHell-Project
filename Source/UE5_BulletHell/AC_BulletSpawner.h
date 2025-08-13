#pragma once

#include "CoreMinimal.h"
#include "STR_BulletInfo.h"
#include "Components/ActorComponent.h"
#include "Engine/DataTable.h"
#include "UObject/NameTypes.h"
#include "define.h"
#include "AC_BulletSpawner.generated.h"

class UObjectPoolSubsystem;
class AAllBulletBase;
class AAllCharacterBase;



UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class UE5_BULLETHELL_API UAC_BulletSpawner : public UActorComponent
{
	GENERATED_BODY()


public:
	UAC_BulletSpawner();


protected:
	virtual void BeginPlay() override;


public:
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;
		

private:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = AC_BulletSpawner_Info, meta = (AllowPrivateAccess = "true"))
	AAllCharacterBase* Owner;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = AC_BulletSpawner_Info, meta = (AllowPrivateAccess = "true"))
	UObjectPoolSubsystem* ObjectPoolSubsystem;

	
	// 탄환 정보 DT
public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UDataTable* DT_BulletInfo;

	// 탄환 정보 DT관련 함수들
public:
	UDataTable* GetBulletDT();
	const FSTR_BulletInfo& GetBulletDT_GetAllInfo(FName _RowName) const;


public:
	void SetACOwner(AAllCharacterBase* _Value);
	void StopAllTimerHandler();


private:
	// CircleIntervalPattern관련 변수들
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = AC_BulletSpawner_CircleIntervalPattern, meta = (AllowPrivateAccess = "true"))
	FTimerHandle CircleIntervalPattern_TimerHandle;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = AC_BulletSpawner_CircleIntervalPattern, meta = (AllowPrivateAccess = "true"))
	int CircleIntervalPattern_MaxBulletNums; // 최대 발사 탄환
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = AC_BulletSpawner_CircleIntervalPattern, meta = (AllowPrivateAccess = "true"))
	int CircleIntervalPattern_CurBulletNums; // n번째 탄환	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = AC_BulletSpawner_CircleIntervalPattern, meta = (AllowPrivateAccess = "true"))
	float CircleIntervalPattern_BulletSpeed; // 탄환 속도
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = AC_BulletSpawner_CircleIntervalPattern, meta = (AllowPrivateAccess = "true"))
	FLinearColor CircleIntervalPattern_BulletColor;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = AC_BulletSpawner_CircleIntervalPattern, meta = (AllowPrivateAccess = "true"))
	bool CircleIntervalPattern_IsBulletTrailOn;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = AC_BulletSpawner_CircleIntervalPattern, meta = (AllowPrivateAccess = "true"))
	float CircleIntervalPattern_BulletTrailLifeTime;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = AC_BulletSpawner_CircleIntervalPattern, meta = (AllowPrivateAccess = "true"))
	float CircleIntervalPattern_BulletTrailWidth;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = AC_BulletSpawner_CircleIntervalPattern, meta = (AllowPrivateAccess = "true"))
	float CircleIntervalPattern_DamageMultiply;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = AC_BulletSpawner_CircleIntervalPattern, meta = (AllowPrivateAccess = "true"))
	float CircleIntervalPattern_BulletLifeTime;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = AC_BulletSpawner_CircleIntervalPattern, meta = (AllowPrivateAccess = "true"))
	float CircleIntervalPattern_PitchDegree;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = AC_BulletSpawner_CircleIntervalPattern, meta = (AllowPrivateAccess = "true"))
	FVector CircleIntervalPattern_LocationOffset;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = AC_BulletSpawner_CircleIntervalPattern, meta = (AllowPrivateAccess = "true"))
	FVector CircleIntervalPattern_BulletScale;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = AC_BulletSpawner_CircleIntervalPattern, meta = (AllowPrivateAccess = "true"))
	float CircleIntervalPattern_TimeInterval; // 발사 시간 간격
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = AC_BulletSpawner_CircleIntervalPattern, meta = (AllowPrivateAccess = "true"))
	float CircleIntervalPattern_AngleStep; // 발사간 각도 차이	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = AC_BulletSpawner_CircleIntervalPattern, meta = (AllowPrivateAccess = "true"))
	float CircleIntervalPattern_StartLocationZ; // 시작 위치Z
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = AC_BulletSpawner_CircleIntervalPattern, meta = (AllowPrivateAccess = "true"))
	float CircleIntervalPattern_StartLocationFromCenter; // 중심으로부터의 거리	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = AC_BulletSpawner_CircleIntervalPattern, meta = (AllowPrivateAccess = "true"))
	bool CircleIntervalPattern_CanDodge;

	// CircleIntervalDropPattern관련 변수들
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = AC_BulletSpawner_CircleIntervalDropPattern, meta = (AllowPrivateAccess = "true"))
	FTimerHandle CircleIntervalDropPattern_TimerHandle;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = AC_BulletSpawner_CircleIntervalDropPattern, meta = (AllowPrivateAccess = "true"))
	int CircleIntervalDropPattern_MaxBulletNums; // 최대 발사 탄환
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = AC_BulletSpawner_CircleIntervalDropPattern, meta = (AllowPrivateAccess = "true"))
	int CircleIntervalDropPattern_CurBulletNums; // n번째 탄환
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = AC_BulletSpawner_CircleIntervalPattern, meta = (AllowPrivateAccess = "true"))
	FLinearColor CircleIntervalDropPattern_BulletColor;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = AC_BulletSpawner_CircleIntervalPattern, meta = (AllowPrivateAccess = "true"))
	bool CircleIntervalDropPattern_IsBulletTrailOn;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = AC_BulletSpawner_CircleIntervalPattern, meta = (AllowPrivateAccess = "true"))
	float CircleIntervalDropPattern_BulletTrailLifeTime;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = AC_BulletSpawner_CircleIntervalPattern, meta = (AllowPrivateAccess = "true"))
	float CircleIntervalDropPattern_BulletTrailWidth;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = AC_BulletSpawner_CircleIntervalPattern, meta = (AllowPrivateAccess = "true"))
	float CircleIntervalDropPattern_DamageMultiply;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = AC_BulletSpawner_CircleIntervalDropPattern, meta = (AllowPrivateAccess = "true"))
	float CircleIntervalDropPattern_BulletLifeTime;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = AC_BulletSpawner_CircleIntervalPattern, meta = (AllowPrivateAccess = "true"))
	FVector CircleIntervalDropPattern_LocationOffset;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = AC_BulletSpawner_CircleIntervalPattern, meta = (AllowPrivateAccess = "true"))
	FVector CircleIntervalDropPattern_BulletScale;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = AC_BulletSpawner_CircleIntervalDropPattern, meta = (AllowPrivateAccess = "true"))
	float CircleIntervalDropPattern_TimeInterval; // 발사 시간 간격
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = AC_BulletSpawner_CircleIntervalDropPattern, meta = (AllowPrivateAccess = "true"))
	float CircleIntervalDropPattern_AngleStep; // 발사간 각도 차이
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = AC_BulletSpawner_CircleIntervalDropPattern, meta = (AllowPrivateAccess = "true"))
	float CircleIntervalDropPattern_StartLocationZ; // 시작 위치Z
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = AC_BulletSpawner_CircleIntervalDropPattern, meta = (AllowPrivateAccess = "true"))
	float CircleIntervalDropPattern_StartLocationFromCenter; // 중심으로부터의 거리
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = AC_BulletSpawner_CircleIntervalDropPattern, meta = (AllowPrivateAccess = "true"))
	float CircleIntervalDropPattern_LineInterval; // 탄막 처음에 배치 간격 정도
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = AC_BulletSpawner_CircleIntervalDropPattern, meta = (AllowPrivateAccess = "true"))
	float CircleIntervalDropPattern_GravityIntervalTime; // 낙하 지연 시간
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = AC_BulletSpawner_CircleIntervalDropPattern, meta = (AllowPrivateAccess = "true"))
	float CircleIntervalDropPattern_GravityIntervalAddTime; // 각 줄별 낙하 지연 시간
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = AC_BulletSpawner_CircleIntervalDropPattern, meta = (AllowPrivateAccess = "true"))
	float CircleIntervalDropPattern_LerpMoveTotalTime;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = AC_BulletSpawner_CircleIntervalPattern, meta = (AllowPrivateAccess = "true"))
	bool CircleIntervalDropPattern_CanDodge;


	// 유도 설정용 변수
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = AC_BulletSpawner_Homing, meta = (AllowPrivateAccess = "true"))
	FTimerHandle HomingPattern_TimerHandle;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = AC_BulletSpawner_Homing, meta = (AllowPrivateAccess = "true"))
	TSubclassOf<AAllBulletBase> HomingPattern_BulletClass;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = AC_BulletSpawner_Homing, meta = (AllowPrivateAccess = "true"))
	AActor* HomingPattern_HomingTarget;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = AC_BulletSpawner_Homing, meta = (AllowPrivateAccess = "true"))
	int HomingPattern_MaxBulletNums; // 최대 발사 탄환
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = AC_BulletSpawner_Homing, meta = (AllowPrivateAccess = "true"))
	int HomingPattern_CurBulletNums; // n번째 탄환
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = AC_BulletSpawner_Homing, meta = (AllowPrivateAccess = "true"))
	float HomingPattern_BulletSpeed;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = AC_BulletSpawner_Homing, meta = (AllowPrivateAccess = "true"))
	float HomingPattern_HomingPower;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = AC_BulletSpawner_CircleIntervalPattern, meta = (AllowPrivateAccess = "true"))
	FLinearColor HomingPattern_BulletColor;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = AC_BulletSpawner_Homing, meta = (AllowPrivateAccess = "true"))
	bool HomingPattern_IsBulletTrailOn;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = AC_BulletSpawner_Homing, meta = (AllowPrivateAccess = "true"))
	float HomingPattern_BulletTrailLifeTime;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = AC_BulletSpawner_Homing, meta = (AllowPrivateAccess = "true"))
	float HomingPattern_BulletTrailWidth;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = AC_BulletSpawner_Homing, meta = (AllowPrivateAccess = "true"))
	float HomingPattern_DamageMultiply;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = AC_BulletSpawner_Homing, meta = (AllowPrivateAccess = "true"))
	float HomingPattern_BulletLifeTime;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = AC_BulletSpawner_Homing, meta = (AllowPrivateAccess = "true"))
	FVector HomingPattern_LocationOffset;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = AC_BulletSpawner_Homing, meta = (AllowPrivateAccess = "true"))
	FVector HomingPattern_BulletScale;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = AC_BulletSpawner_Homing, meta = (AllowPrivateAccess = "true"))
	float HomingPattern_TimeInterval;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = AC_BulletSpawner_Homing, meta = (AllowPrivateAccess = "true"))
	FVector HomingPattern_StartLocation; // 애님 노티파이에서 소켓 이름으로 위치 찾아서 설정하기
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = AC_BulletSpawner_Homing, meta = (AllowPrivateAccess = "true"))
	FVector HomingPattern_ForwardLocation; // 애님 노티파이에서 소켓 이름으로 위치 찾아서 설정하기
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = AC_BulletSpawner_Homing, meta = (AllowPrivateAccess = "true"))
	float HomingPattern_BulletStartDirectionOffsetMin = 0.0f;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = AC_BulletSpawner_Homing, meta = (AllowPrivateAccess = "true"))
	float HomingPattern_BulletStartDirectionOffsetMax = 0.0f;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = AC_BulletSpawner_Homing, meta = (AllowPrivateAccess = "true"))
	bool HomingPattern_CanDodge;
	

protected:
	bool CheckObjectPoolSubsystem();
	bool CheckOwner();
	

	// 플레이어 탄환 발사 함수들
public:
	// _BulletClass: 탄환 클래스, _SpawnLoc: 탄환 발사 위치, _Dir: 탄환 발사 방향(분산도 적용 전), _Dispersion: 탄분산도, _Exponent: 탄포집도
	void RangeWeapon_Rifle_Fire(TSubclassOf<AAllBulletBase> _BulletClass, FVector _SpawnLoc, FVector _Dir, float _DamageMultiply = 1.0f, float _Dispersion = 0.05f, float _Exponent = 3.0f, bool _IsAiming = false);
	void RangeWeapon_Shotgun_Fire(TSubclassOf<AAllBulletBase> _BulletClass, int _NumofBullets, FVector _SpawnLoc, FVector _Dir, float _DamageMultiply = 1.0f, float _Dispersion = 0.05f, float _Exponent = 3.0f, bool _IsAiming = false);


	// 몬스터 탄환 발사 함수들
public:
	// 터렛 탄환
	void MonsterAttack_Turret1_FireSingle(TSubclassOf<AAllBulletBase> _BulletClass, FVector _SpawnLoc, FVector _Dir, float _BulletSpeed, int _BulletDamage, float _LifeTime = 10.0f);


	// 보스 몬스터 탄환 발사 패턴 함수들
public:
	// 원형 탄막(원의 중심에서 동일한 간격으로 발사)
	UFUNCTION(BlueprintCallable, Category = "BulletSpawner_MonsterPattern")
	void MonsterAttack_CirclePattern(int _BulletNums, float _BulletSpeed, FLinearColor _BulletColor, bool _IsBulletTrailOn = true, float _BulletTrailLifeTime = 0.15f, float _BulletTrailWidth = 20.0f, float _DamageMultiply = 1.0f, float _LifeTime = 10.0f, float _RollDegree = 0.0f, float _PitchDegree = 0.0f, FVector _LocationOffset = FVector(0.0f, 0.0f, 0.0f), FVector _BulletScale = FVector(1.0f, 1.0f, 1.0f), bool _IsTargetingToTarget = false, bool _CanDodge = true);
	// 랜덤 원형 탄막(원의 중심에서 랜덤한 방향과 랜덤한 위치(Radius값)에서 발사)
	UFUNCTION(BlueprintCallable, Category = "BulletSpawner_MonsterPattern")
	void MonsterAttack_RandomCirclePattern(int _BulletNums, float _BulletSpeed, FLinearColor _BulletColor, bool _IsBulletTrailOn = true, float _BulletTrailLifeTime = 0.15f, float _BulletTrailWidth = 20.0f, float _DamageMultiply = 1.0f, float _LifeTime = 10.0f, float _RollDegree = 0.0f, FVector _LocationOffset = FVector(0.0f, 0.0f, 0.0f), FVector _BulletScale = FVector(1.0f, 1.0f, 1.0f), float _StartLocationFromCenterMin = 0.0f, float _StartLocationFromCenterMax = 0.0f, bool _IsTargetingToTarget = false, bool _CanDodge = true);

	// 정면 기준 호를 그리는 탄막
	UFUNCTION(BlueprintCallable, Category = "BulletSpawner_MonsterPattern")
	void MonsterAttack_SpiralPattern(int _BulletNums, float _BulletSpeed, FLinearColor _BulletColor, bool _IsBulletTrailOn = true, float _BulletTrailLifeTime = 0.15f, float _BulletTrailWidth = 20.0f, float _DamageMultiply = 1.0f, float _LifeTime = 10.0f, float _RollDegree = 0.0f, FVector _LocationOffset = FVector(0.0f, 0.0f, 0.0f), FVector _BulletScale = FVector(1.0f, 1.0f, 1.0f), bool _IsTargetingToTarget = false, float _StartRadius = 0.0f, float _EndRadius = 0.0f, float _AngleMulitply = 1.0f, float _LineSpace = 1.0f, bool _CanDodge = true);
	// 랜덤하게 정면 기준 호를 그리는 탄막
	UFUNCTION(BlueprintCallable, Category = "BulletSpawner_MonsterPattern")
	void MonsterAttack_RandomSpiralPattern(int _BulletNums, float _BulletSpeed, FLinearColor _BulletColor, bool _IsBulletTrailOn = true, float _BulletTrailLifeTime = 0.15f, float _BulletTrailWidth = 20.0f, float _DamageMultiply = 1.0f, float _LifeTime = 10.0f, float _RollDegree = 0.0f, FVector _LocationOffset = FVector(0.0f, 0.0f, 0.0f), FVector _BulletScale = FVector(1.0f, 1.0f, 1.0f), bool _IsTargetingToTarget = false, float _StartRadius = 0.0f, float _EndRadius = 0.0f, float _AngleMulitply = 1.0f, float _LineSpace = 1.0f, bool _CanDodge = true);

	// + 모양 탄막 패턴
	UFUNCTION(BlueprintCallable, Category = "BulletSpawner_MonsterPattern")
	void MonsterAttack_CrossPattern(int _BulletNums, float _BulletSpeed, FLinearColor _BulletColor, bool _IsBulletTrailOn = true, float _BulletTrailLifeTime = 0.15f, float _BulletTrailWidth = 20.0f, float _DamageMultiply = 1.0f, float _LifeTime = 10.0f, float _RollDegree = 0.0f, FVector _LocationOffset = FVector(0.0f, 0.0f, 0.0f), float _LocationFromCenter = 350.0f, FVector _BulletScale = FVector(1.0f, 1.0f, 1.0f), bool _TargettingToTarget = false, float _StartRadius = 0.0f, float _EndRadius = 0.0f, float _AngleMultiply = 1.0f, bool _CanDodge = true);

	// 딜레이를 이용한 원형 탄막
	// 여러 갈래로 동시에 쏘고 싶으면 각도를 크게 조절하면 된다!, 최종 발사 개수좀 늘리고
	UFUNCTION(BlueprintCallable, Category = "BulletSpawner_MonsterPattern")
	void MonsterAttack_SetAndRunCircleIntervalPattern(int _BulletNums, float _BulletSpeed, FLinearColor _BulletColor, bool _IsBulletTrailOn = false, float _BulletTrailLifeTime = 0.15f, float _BulletTrailWidth = 20.0f, float _DamageMultiply = 1.0f, float _LifeTime = 10.0f, float _PitchDegree = 0.0f, FVector _LocationOffset = FVector(0.0f, 0.0f, 0.0f), FVector _BulletScale = FVector(1.0f, 1.0f, 1.0f), float _TimeInterval = 0.02f, float _AngleStep = 6.0f, float _StartLocationZ = 0.0f, float _StartLocationFromCenter = 200.0f, bool _CanDodge = true);
	void CircleIntervalPattern();

	// 딜레이를 이용한 원형 낙하 탄막
	UFUNCTION(BlueprintCallable, Category = "BulletSpawner_MonsterPattern")
	void MonsterAttack_SetAndRunCircleIntervalDropPattern(int _BulletNums, FLinearColor _BulletColor, bool _IsBulletTrailOn = false, float _BulletTrailLifeTime = 0.15f, float _BulletTrailWidth = 20.0f, float _DamageMultiply = 1.0f, float _BulletLifeTime = 10.0f, FVector _LocationOffset = FVector(0.0f, 0.0f, 0.0f), FVector _BulletScale = FVector(1.0f, 1.0f, 1.0f), float _TimeInterval = 0.002f, float _AngleStep = 17.0f, float _StartLocationZ = 200.0f, float _StartLocationFromCenter = 300.0f, float _LineInterval = 5.0f, float _GravityIntervalTime = 2.5f, float _GravityIntervalAddTime = 0.15f, float _LerpMoveTotalTime = 0.5f, bool _CanDodge = true);
	void CircleIntervalDropPattern();

	// 유도 탄환
	UFUNCTION(BlueprintCallable, Category = "BulletSpawner_MonsterPattern")
	void MonsterAttack_SetAndRunHomingPattern(TSubclassOf<AAllBulletBase> _BulletClass, int _BulletNums, float _BulletSpeed, float _BulletHomingPower, FLinearColor _BulletColor, bool _IsBulletTrailOn = true, float _BulletTrailLifeTime = 0.15f, float _BulletTrailWidth = 20.0f, float _DamageMultiply = 1.0f, float _BulletLifeTime = 10.0f, FVector _LocationOffset = FVector(0.0f, 0.0f, 0.0f), FVector _BulletScale = FVector(1.0f, 1.0f, 1.0f), float _TimerInterval = 0.05f, FVector _StartLocation = FVector::ZeroVector, FVector _ForwardLocation = FVector::ZeroVector, float _StartDirectionOffsetMin = 0.0f, float _StartDirectionOffsetMax = 25.0f, bool _CanDodge = true);
	void HomingPattern();


// 일반 몬스터 탄막 패턴
public:
	// 보스 Spiral이랑 사실상 같음(함수 분리)
	void MonsterAttack_NormalEnemy_SpiralPattern(TSubclassOf<AAllBulletBase> _BulletClass, int _BulletNums, float _BulletSpeed, bool _IsBulletTrailOn, float _BulletTrailLifeTime, float _BulletTrailWidth, float _DamageMultiply, float _LifeTime, float _RollDegree, FVector _LocationOffset, FVector _BulletScale, bool _IsTargetingToTarget, float _StartRadius, float _EndRadius, float _AngleMulitply, float _LineSpace, bool _CanDodge);


	// 탄환 클래스 상관 없이 발사하는 함수
public:
	void FireAnyBulletClass(TSubclassOf<AAllBulletBase> _BulletClass, FVector _SpawnLoc, FVector _Dir, int _BulletDamage, float _LifeTime = 10.0f, FName _CollisionName = NAME_None);
	void FireArcAnyBulletClass(TSubclassOf<AAllBulletBase> _BulletClass, FVector _SpawnLoc, FVector _DestLoc, float _ArcParam = 0.7f, int _BulletDamage = 10, float _LifeTime = 10.0f, FName _CollisionName = NAME_None, bool _IsDrawDebugLine = false);


	// AOE 탄환 발사
public:
	void SpawnAOEBullet(FVector _StartLocation, float _LifeTime, float _Damage, FVector _ChangeScale3DRatio = FVector(0.013f, 0.013f, 0.0065f));


	// 탄환 비활성화 관련
public:
	void StopAllBulletsByType(ESTOPBULLETTYPE _StopBulletType);
};