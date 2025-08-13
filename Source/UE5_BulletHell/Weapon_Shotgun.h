#pragma once

#include "CoreMinimal.h"
#include "AllWeaponBase.h"
#include "Weapon_Shotgun.generated.h"

class UAC_BulletSpawner;



UCLASS()
class UE5_BULLETHELL_API AWeapon_Shotgun : public AAllWeaponBase
{
	GENERATED_BODY()
	

public:
	AWeapon_Shotgun();


protected:
	void BeginPlay() override;
	void Tick(float DeltaTime) override;

	void WeaponFire(FVector _ImpactLocation, bool _IsAiming, float _DamageMultiply) override;


private:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Info, Meta = (AllowPrivateAccess = true))
	UAC_BulletSpawner* BulletSpawner;
};
