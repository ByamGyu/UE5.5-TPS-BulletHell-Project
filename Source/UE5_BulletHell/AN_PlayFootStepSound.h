#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimNotifies/AnimNotify_PlaySound.h"
#include "STR_DrawDebugInfo.h"
#include "AN_PlayFootStepSound.generated.h"



UCLASS()
class UE5_BULLETHELL_API UAN_PlayFootStepSound : public UAnimNotify_PlaySound
{
	GENERATED_BODY()
	

public:
	UAN_PlayFootStepSound();
	void Notify(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, const FAnimNotifyEventReference& EventReference) override;


public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FName SocketName;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FSTR_DrawDebugInfo DrawDebugInfo;


private:
	UPROPERTY()
	float RayLength;
};
