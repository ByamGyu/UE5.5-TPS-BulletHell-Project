#pragma once

#include "CoreMinimal.h"
#include "AllWeaponBase.h"
#include "Weapon_PlayerCharacterSword.generated.h"



UCLASS()
class UE5_BULLETHELL_API AWeapon_PlayerCharacterSword : public AAllWeaponBase
{
	GENERATED_BODY()
	

public:
	AWeapon_PlayerCharacterSword();


protected:
	virtual void BeginPlay() override;


public:
	virtual void Tick(float DeltaTime) override;


private:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Info_IconPath, meta = (AllowPrivateAccess = "true"))
	float MeleeAttackInterval;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Info_IconPath, meta = (AllowPrivateAccess = "true"))
	bool CanAttack;
	UPROPERTY()
	FTimerHandle TimerHandle_InitAttackInterval;


public:
	void TimerHandleFunc_RunInitAttackInterval();
	void RunInitAttackInterval();

	void SetMeleeWeaponAttackInterval(float _Value);
	float GetMeleeWeaponAttackInterval() { return MeleeAttackInterval; }
	void SetMeleeWeaponCanAttack(bool _Value) { CanAttack = _Value; }
	bool GetMeleeWeaponCanAttack() { return CanAttack; }
};
