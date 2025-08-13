#include "Enemy_Boss_FinalAniminstance.h"



UEnemy_Boss_FinalAniminstance::UEnemy_Boss_FinalAniminstance()
{

}

void UEnemy_Boss_FinalAniminstance::NativeInitializeAnimation()
{
	Super::NativeInitializeAnimation();


	if (Owner != nullptr)
	{
		if (OwnerMovementComponent == nullptr)
		{
			UCharacterMovementComponent* tmpMC = Cast<UCharacterMovementComponent>(Owner->GetMovementComponent());
			if (tmpMC != nullptr) OwnerMovementComponent = tmpMC;
		}
	}
}

void UEnemy_Boss_FinalAniminstance::NativeUpdateAnimation(float DeltaSeconds)
{
	Super::NativeUpdateAnimation(DeltaSeconds);


	if (OwnerMovementComponent != nullptr)
	{
		CurMovementMode = OwnerMovementComponent->MovementMode;
	}
}
