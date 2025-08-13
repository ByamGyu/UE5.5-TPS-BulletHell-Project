#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimNotifies/AnimNotify.h"
#include "Engine/EngineTypes.h"
#include "AN_InitState.generated.h"



UCLASS()
class UE5_BULLETHELL_API UAN_InitState : public UAnimNotify
{
	GENERATED_BODY()
	

public:
	virtual void Notify(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation) override;


public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Random Section")
	bool IsInitState;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Random Section")
	bool IsInitControllerRotationYaw;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Random Section")
	bool IsActiveGravity;

	// 아무것도 바꾸고 싶지 않으면 EMovementMode::MOVE_Custom으로 설정할 것
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Random Section")
	TEnumAsByte<EMovementMode> MovementMode = EMovementMode::MOVE_Walking;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Random Section")
	bool IsStopMovementImmediately;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Random Section")
	bool IsHideGrapplingHookActors;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Random Section")
	bool IsInitGrapplingHookCoolTime;
};
