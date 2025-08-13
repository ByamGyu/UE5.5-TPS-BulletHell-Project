#pragma once

#include "EngineMinimal.h"
#include "AllBulletBase.h"
#include "Bullet_Test.generated.h"



UCLASS()
class UE5_BULLETHELL_API ABullet_Test : public AAllBulletBase
{
	GENERATED_BODY()
	

public:
	ABullet_Test();


protected:
	virtual void BeginPlay() override;
	virtual void PostInitializeComponents() override;	

	virtual void NotifyHit(class UPrimitiveComponent* MyComp, AActor* Other, class UPrimitiveComponent* OtherComp, bool bSelfMoved, FVector HitLocation, FVector HitNormal, FVector NormalImpulse, const FHitResult& Hit) override;
};
