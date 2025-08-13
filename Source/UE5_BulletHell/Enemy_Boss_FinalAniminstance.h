#pragma once

#include "CoreMinimal.h"
#include "AllMonsterAnimInstanceBase.h"
#include "Enemy_Boss_FinalAniminstance.generated.h"



UCLASS()
class UE5_BULLETHELL_API UEnemy_Boss_FinalAniminstance : public UAllMonsterAnimInstanceBase
{
	GENERATED_BODY()
	

public:
	UEnemy_Boss_FinalAniminstance();


protected:
	virtual void NativeInitializeAnimation() override;
	virtual void NativeUpdateAnimation(float DeltaSeconds) override;


private:
	UPROPERTY()
	UCharacterMovementComponent* OwnerMovementComponent;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Info, Meta = (AllowPrivateAccess = true))
	TEnumAsByte<EMovementMode> CurMovementMode = MOVE_Walking;
	
};
