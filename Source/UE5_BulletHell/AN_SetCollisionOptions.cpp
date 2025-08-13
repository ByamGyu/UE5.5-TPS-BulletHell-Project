#include "AN_SetCollisionOptions.h"
#include "Animation/AnimInstance.h"
#include "Animation/AnimMontage.h"
#include "Components/SkeletalMeshComponent.h"
#include "AllCharacterBase.h"



UAN_SetCollisionOptions::UAN_SetCollisionOptions()
{

}

void UAN_SetCollisionOptions::Notify(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation)
{
	Super::Notify(MeshComp, Animation);


	Owner = Cast<AAllCharacterBase>(MeshComp->GetOwner());
	if (Owner == nullptr)
	{
		if (GEngine != nullptr) GEngine->AddOnScreenDebugMessage(-1, 3, FColor::Red, TEXT("AN_SetCollisionOptions::Notify: Owner Is nullptr"));
		return;
	}


	if (IsEnableCollision == true)
	{
		Owner->SetTimerHandleVarResetAfterTime(ResetAfterTime);
		Owner->SetTimerHandleVarIsEnableCollision(IsEnableCollision);
		Owner->SetTimerHandleVarIsEnableGravity(IsEnableGravity);

		Owner->GetCapsuleComponent()->SetEnableGravity(IsEnableGravity);
		Owner->GetCapsuleComponent()->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
		Owner->GetMesh()->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	}
	else if(IsEnableCollision == false)
	{
		Owner->SetTimerHandleVarResetAfterTime(ResetAfterTime);
		Owner->SetTimerHandleVarIsEnableCollision(IsEnableCollision);
		Owner->SetTimerHandleVarIsEnableGravity(IsEnableGravity);

		Owner->GetCapsuleComponent()->SetEnableGravity(false);
		Owner->GetCapsuleComponent()->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		Owner->GetMesh()->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	}

	Owner->TimerHandleFunc_RunResetCollisionOptions();
}