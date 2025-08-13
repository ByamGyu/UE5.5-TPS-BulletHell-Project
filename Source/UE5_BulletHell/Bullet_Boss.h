#pragma once

#include "CoreMinimal.h"
#include "AllBulletBase.h"
#include "STR_BulletInfo.h"
#include "Bullet_Boss.generated.h"

class UNiagaraComponent;
class UNiagaraSystem;
class UProjectileMovementComponent;
class USphereComponent;



UCLASS()
class UE5_BULLETHELL_API ABullet_Boss : public AAllBulletBase
{
	GENERATED_BODY()
	


public:
	ABullet_Boss();


protected:
	virtual void BeginPlay() override;


public:
	virtual void Tick(float DeltaTime) override;


public:
	// Mesh 색상 설정
	void ChangeMeshColor(FLinearColor _Color) override;


	// BulletTrail 설정
	void SetBulletTrailOnOff(bool _Value) override;
	void SetBulletTrailColor(FLinearColor _Color) override;
	void SetBulletTrailLifeTime(float _Value = 0.25f) override;
	void SetBulletTrailRibbonWidth(float _Value = 10.0f) override;
};
