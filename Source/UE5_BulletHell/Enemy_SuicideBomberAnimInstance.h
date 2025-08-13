#pragma once

#include "CoreMinimal.h"
#include "AllMonsterAnimInstanceBase.h"
#include "Enemy_SuicideBomberAnimInstance.generated.h"



UCLASS()
class UE5_BULLETHELL_API UEnemy_SuicideBomberAnimInstance : public UAllMonsterAnimInstanceBase
{
	GENERATED_BODY()
	

public:
	UEnemy_SuicideBomberAnimInstance();


protected:
	virtual void NativeInitializeAnimation() override;
	virtual void NativeUpdateAnimation(float DeltaSeconds) override;
};
