#pragma once

#include "CoreMinimal.h"
#include "AllBulletBase.h"
#include "Bullet_Turret1.generated.h"



UCLASS()
class UE5_BULLETHELL_API ABullet_Turret1 : public AAllBulletBase
{
	GENERATED_BODY()
	

public:
	ABullet_Turret1();


protected:
	virtual void BeginPlay() override;
	virtual void PostInitializeComponents() override;

	virtual void NotifyHit(class UPrimitiveComponent* MyComp, AActor* Other, class UPrimitiveComponent* OtherComp, bool bSelfMoved, FVector HitLocation, FVector HitNormal, FVector NormalImpulse, const FHitResult& Hit) override;
};
