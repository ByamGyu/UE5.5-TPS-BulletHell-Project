#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimNotifies/AnimNotify.h"
#include "AN_StopAnimation.generated.h"

class AAllCharacterBase;
class UAnimInstance;



UCLASS()
class UE5_BULLETHELL_API UAN_StopAnimation : public UAnimNotify
{
	GENERATED_BODY()
	

public:
	UAN_StopAnimation();


protected:
	virtual void Notify(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation) override;


public:
	// 영원히 애니메이션을 정지시킬 것인가? (조심)
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool IsStopEternally = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float BlendOutTime = 0.25f;


private:
	UPROPERTY()
	AAllCharacterBase* Owner;
	UPROPERTY()
	UAnimInstance* OwerAnimInst;
};
