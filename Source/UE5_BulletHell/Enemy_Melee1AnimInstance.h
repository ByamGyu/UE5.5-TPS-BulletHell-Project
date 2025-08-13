#pragma once

#include "CoreMinimal.h"
#include "AllMonsterAnimInstanceBase.h"
#include "Enemy_Melee1AnimInstance.generated.h"



UCLASS()
class UE5_BULLETHELL_API UEnemy_Melee1AnimInstance : public UAllMonsterAnimInstanceBase
{
	GENERATED_BODY()

	

public:
	UEnemy_Melee1AnimInstance();


protected:
	virtual void NativeInitializeAnimation() override;
	virtual void NativeUpdateAnimation(float DeltaSeconds) override;
};
