#pragma once

#include "CoreMinimal.h"
#include "AllMonsterBase.h"
#include "Enemy_Range1.generated.h"



UCLASS()
class UE5_BULLETHELL_API AEnemy_Range1 : public AAllMonsterBase
{
	GENERATED_BODY()
	

public:
	AEnemy_Range1();


protected:
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;


public:
	void CalculateCurHPWithDamage(const int _Damage, const FVector _AttackerLoc, const FVector _AttackerUpVector, const FVector _AttackerRightVector) override;

	void Dead(const FVector _AttackerLocation = FVector(-1.0f, -1.0f, -1.0f), bool _IsRandomPlayDeathAnim = false) override;
	void PlayDeathAnimation(const FVector _AttackerLocation = FVector(-1.0f, -1.0f, -1.0f), bool _IsRandomPlayDeathAnim = false) override;

	void SetActive(const bool _Value) override;
};
