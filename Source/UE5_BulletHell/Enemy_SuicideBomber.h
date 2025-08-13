#pragma once

#include "CoreMinimal.h"
#include "AllMonsterBase.h"
#include "Enemy_SuicideBomber.generated.h"



UCLASS()
class UE5_BULLETHELL_API AEnemy_SuicideBomber : public AAllMonsterBase
{
	GENERATED_BODY()
	

public:
	AEnemy_SuicideBomber();


protected:
	virtual void BeginPlay();
	virtual void Tick(float DeltaTime) override;


public:
	void CalculateCurHPWithDamage(const int _Damage, const FVector _AttackerLoc, const FVector _AttackerUpVector, const FVector _AttackerRightVector) override;
};
