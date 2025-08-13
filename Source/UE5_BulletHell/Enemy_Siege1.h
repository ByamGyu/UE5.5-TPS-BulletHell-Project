#pragma once

#include "CoreMinimal.h"
#include "AllMonsterBase.h"
#include "Enemy_Siege1.generated.h"



UCLASS()
class UE5_BULLETHELL_API AEnemy_Siege1 : public AAllMonsterBase
{
	GENERATED_BODY()
	

public:
	AEnemy_Siege1();


protected:
	virtual void BeginPlay();
	virtual void Tick(float DeltaTime) override;


public:
	void CalculateCurHPWithDamage(const int _Damage, const FVector _AttackerLoc, const FVector _AttackerUpVector, const FVector _AttackerRightVector) override;
};
