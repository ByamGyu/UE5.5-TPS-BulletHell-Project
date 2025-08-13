#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "BulletSpawnerOnlyTest.generated.h"

class UObjectPoolSubsystem;



UCLASS()
class UE5_BULLETHELL_API ABulletSpawnerOnlyTest : public AActor
{
	GENERATED_BODY()
	
	// 언리얼 에디터에서 디테일 창 조작하면서 즉각적으로 패턴 확인하는 용도의 클래스임
	// 절대 정식 클래스 아님. 실수로 어딘가에 배치하지 말 것!!!


public:
	ABulletSpawnerOnlyTest();


protected:
	virtual void BeginPlay() override;


public:
	virtual void Tick(float DeltaTime) override;


private:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Info, meta = (AllowPrivateAccess = "true"))
	UStaticMeshComponent* Mesh;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Info, meta = (AllowPrivateAccess = "true"))
	UObjectPoolSubsystem* ObjectPoolSubsystem;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Info, meta = (AllowPrivateAccess = "true"))
	int DefaultBulletNums;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Info, meta = (AllowPrivateAccess = "true"))
	float DefaultBulletSpeed;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Info, meta = (AllowPrivateAccess = "true"))
	float DefaultRadiusMin;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Info, meta = (AllowPrivateAccess = "true"))
	float DefaultRadiusMax;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Info, meta = (AllowPrivateAccess = "true"))
	float DefaultRadiusStart;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Info, meta = (AllowPrivateAccess = "true"))
	float DefaultRadiusEnd;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Info, meta = (AllowPrivateAccess = "true"))
	float DefaultSpiralStep;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Info, meta = (AllowPrivateAccess = "true"))
	float DefaultRollDegree;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Info, meta = (AllowPrivateAccess = "true"))
	bool Active_CircularPattern;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Info, meta = (AllowPrivateAccess = "true"))
	bool Active_RandomCirclePattern;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Info, meta = (AllowPrivateAccess = "true"))
	bool Active_SpiralPattern;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Info, meta = (AllowPrivateAccess = "true"))
	bool Active_RandomSpiralPattern;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Info, meta = (AllowPrivateAccess = "true"))
	bool Active_CrossPattern;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Info, meta = (AllowPrivateAccess = "true"))
	bool Active_CircleIntervalPattern;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Info, meta = (AllowPrivateAccess = "true"))
	bool Active_CircleIntervalDropPattern;


	// CircleIntervalPattern관련 변수들
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Info, meta = (AllowPrivateAccess = "true"))
	float CircleIntervalPattern_TimeInterval; // 발사 시간 간격
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Info, meta = (AllowPrivateAccess = "true"))
	float CircleIntervalPattern_AngleStep; // 발사간 각도 차이
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Info, meta = (AllowPrivateAccess = "true"))
	FTimerHandle CircleIntervalPattern_TimerHandle;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Info, meta = (AllowPrivateAccess = "true"))
	int CircleIntervalPattern_CurBulletNums; // n번째 탄환
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Info, meta = (AllowPrivateAccess = "true"))
	int CircleIntervalPattern_MaxBulletNums; // 최대 발사 탄환

	// CircleIntervalDropPattern관련 변수들
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Info, meta = (AllowPrivateAccess = "true"))
	float CircleIntervalDropPattern_TimeInterval; // 발사 시간 간격
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Info, meta = (AllowPrivateAccess = "true"))
	float CircleIntervalDropPattern_AngleStep; // 발사간 각도 차이
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Info, meta = (AllowPrivateAccess = "true"))
	float CircleIntervalDropPattern_GravityIntervalTime = 2.5f;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Info, meta = (AllowPrivateAccess = "true"))
	float CircleIntervalDropPattern_DefaultGravityIntervalTime = 2.5f;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Info, meta = (AllowPrivateAccess = "true"))
	FTimerHandle CircleIntervalDropPattern_TimerHandle;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Info, meta = (AllowPrivateAccess = "true"))
	int CircleIntervalDropPattern_CurBulletNums; // n번째 탄환
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Info, meta = (AllowPrivateAccess = "true"))
	int CircleIntervalDropPattern_MaxBulletNums; // 최대 발사 탄환

	// 유도 설정용 변수
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Info, meta = (AllowPrivateAccess = "true"))
	AActor* HomingTarget;


	// 탄환 생성 함수들
public:
	// 원형 탄막(원의 중심에서 동일한 간격으로 발사)
	void CirclePattern(int BulletNums, float BulletSpeed, float RollDegree = 0.0f);
	// 랜덤 원형 탄막(원의 중심에서 랜덤한 방향과 랜덤한 위치(Radius값)에서 발사)
	void RandomCirclePattern(int BulletNums, float BulletSpeed, float RadiusMin, float RadiusMax);

	// 정면 기준 호를 그리는 탄막
	void SpiralPattern(int BulletNums, float BulletSpeed, float StartRadius, float EndRadius, float RollDegree = 0.0f, float AngleMulitply = 1.0f);
	// 랜덤하게 정면 기준 호를 그리는 탄막
	void RandomSpiralPattern(int BulletNums, float BulletSpeed, float StartRadius, float EndRadius, float AngleMulitply);

	// + 모양 탄막 패턴
	void CrossPattern(int BulletNums, float BulletSpeed, float StartRadius, float EndRadius, float RollDegree = 0.0f, float AngleMultiply = 1.0f);

	// 딜레이를 이용한 원형 탄막
	// 여러 갈래로 동시에 쏘고 싶으면 각도를 크게 조절하면 된다!, 최종 발사 개수좀 늘리고
	void RunCircleIntervalPattern();
	void CircleIntervalPattern();

	// 딜레이를 이용한 원형 낙하 탄막
	void RunCircleIntervalDropPattern();
	void CircleIntervalDropPattern();
};
