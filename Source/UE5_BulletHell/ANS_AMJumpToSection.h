#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimNotifies/AnimNotifyState.h"
#include "ANS_AMJumpToSection.generated.h"



UCLASS()
class UE5_BULLETHELL_API UANS_AMJumpToSection : public UAnimNotifyState
{
	GENERATED_BODY()
	

public:
	virtual void NotifyBegin(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, float TotalDuration, const FAnimNotifyEventReference& EventReference) override;
	virtual void NotifyTick(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, float FrameDeltaTime, const FAnimNotifyEventReference& EventReference) override;
	virtual void NotifyEnd(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, const FAnimNotifyEventReference& EventReference) override;


public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	// false일 경우 arr_SectionNames의 0번째 인덱스로 점프함
	bool IsRandomJumpSection = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<FName> arr_SectionNames;
};
