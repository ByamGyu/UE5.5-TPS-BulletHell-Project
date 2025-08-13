#pragma once

#include "CoreMinimal.h"
#include "AllBulletBase.h"
#include "Bullet_Enemy_Siege1.generated.h"

class UObjectPoolSubsystem;



UCLASS()
class UE5_BULLETHELL_API ABullet_Enemy_Siege1 : public AAllBulletBase
{
	GENERATED_BODY()
	

public:
	ABullet_Enemy_Siege1();


protected:
	virtual void BeginPlay() override;
	virtual void PostInitializeComponents() override;


	virtual void NotifyHit(class UPrimitiveComponent* MyComp, AActor* Other, class UPrimitiveComponent* OtherComp, bool bSelfMoved, FVector HitLocation, FVector HitNormal, FVector NormalImpulse, const FHitResult& Hit) override;


private:
	UPROPERTY()
	UObjectPoolSubsystem* ObjectPoolSubsystem;
};
