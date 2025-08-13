#include "PlayerAttackMeleeNotifyState.h"
#include "PlayerCharacter.h"
#include "DrawDebugHelpers.h"



UPlayerAttackMeleeNotifyState::UPlayerAttackMeleeNotifyState()
{
}

void UPlayerAttackMeleeNotifyState::NotifyBegin(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, float TotalDuration)
{
	arrHittedResults.Empty();

	AActor* tmpOwner = MeshComp->GetOwner();
	if (tmpOwner != nullptr)
	{
		APlayerCharacter* tmpCharacter = Cast<APlayerCharacter>(tmpOwner);
		if (tmpCharacter != nullptr)
		{
			Owner = tmpCharacter;
			World = tmpCharacter->GetWorld(); // World = GetWorld(); 이게 에러나면 Owner에서 GetWorld() 할 것
			Damage = tmpCharacter->GetDamage() * 5.0f;
		}
	}
}

void UPlayerAttackMeleeNotifyState::NotifyTick(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, float FrameDeltaTime)
{
}

void UPlayerAttackMeleeNotifyState::NotifyEnd(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation)
{
}
