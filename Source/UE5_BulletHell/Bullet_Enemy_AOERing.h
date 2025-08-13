#pragma once

#include "CoreMinimal.h"
#include "AllBulletBase.h"
#include "Bullet_Enemy_AOERing.generated.h"



UCLASS()
class UE5_BULLETHELL_API ABullet_Enemy_AOERing : public AAllBulletBase
{
	GENERATED_BODY()
	

public:
	ABullet_Enemy_AOERing();


protected:
	virtual void BeginPlay() override;
	virtual void PostInitializeComponents() override;


	virtual void NotifyHit(class UPrimitiveComponent* MyComp, AActor* Other, class UPrimitiveComponent* OtherComp, bool bSelfMoved, FVector HitLocation, FVector HitNormal, FVector NormalImpulse, const FHitResult& Hit) override;
	virtual void NotifyActorBeginOverlap(AActor* OtherActor) override;


public:
	void SetActive(bool _IsActive, FName _CollisionName) override;


private:
	UPROPERTY()
	FTimerHandle TimerHandle_ChangeScale3D;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Info, meta = (AllowPrivateAccess = "true"))
	FVector ChangeScale3DRatio;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Info, meta = (AllowPrivateAccess = "true"))
	TArray<AActor*> arr_OverlappedActors;


public:
	// 75프레임 기준
	void TimerHandleFunc_RunChangeScale3D();
	void ChangeScale3D();

	void SetChangeScale3DRatio(FVector _ChangeScale3DValue);
	FVector GetChangeScale3DRatio() { return ChangeScale3DRatio; }
};
