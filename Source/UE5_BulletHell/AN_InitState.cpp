#include "AN_InitState.h"
#include "Animation/AnimInstance.h"
#include "Animation/AnimMontage.h"
#include "Components/SkeletalMeshComponent.h"
#include "PlayerCharacter.h"



void UAN_InitState::Notify(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation)
{
	APlayerCharacter* tmpPlayer = Cast<APlayerCharacter>(MeshComp->GetOwner());
	if (tmpPlayer == nullptr)
	{
		if (GEngine != nullptr)
		{
			GEngine->AddOnScreenDebugMessage(-1, 3, FColor::Red, TEXT("AN_InitState::Notify: This Is Not PlayerCharacter Class"));
		}

		return;
	}


	if (IsInitState == true)
	{
		tmpPlayer->SetState(EPLAYER_STATE::IDLE);
	}

	if (IsInitControllerRotationYaw == true)
	{
		tmpPlayer->bUseControllerRotationYaw = true;
	}
	else
	{
		tmpPlayer->bUseControllerRotationYaw = false;
	}

	if (IsActiveGravity == true)
	{
		UCharacterMovementComponent* tmpMovementComp = tmpPlayer->GetCharacterMovement();
		tmpMovementComp->GravityScale = 1.0f;
	}
	else
	{
		UCharacterMovementComponent* tmpMovementComp = tmpPlayer->GetCharacterMovement();
		tmpMovementComp->GravityScale = 0.0f;
	}

	if (MovementMode != EMovementMode::MOVE_Custom)
	{
		UCharacterMovementComponent* tmpMovementComp = tmpPlayer->GetCharacterMovement();
		tmpMovementComp->SetMovementMode(MovementMode);
	}

	if (IsStopMovementImmediately == true)
	{
		UCharacterMovementComponent* tmpMovementComp = tmpPlayer->GetCharacterMovement();
		tmpMovementComp->StopMovementImmediately();
	}

	if (IsHideGrapplingHookActors == true)
	{
		tmpPlayer->SetShowGrapplingHookActors(true);
	}
	else
	{
		tmpPlayer->SetShowGrapplingHookActors(false);
	}

	if (IsInitGrapplingHookCoolTime == true)
	{
		tmpPlayer->SetIsGrapplingHookMoveActive(false);
	}
}