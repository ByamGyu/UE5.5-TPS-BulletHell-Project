#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimNotifies/AnimNotify.h"
#include "AN_AMJumpToSection.generated.h"



UCLASS()
class UE5_BULLETHELL_API UAN_AMJumpToSection : public UAnimNotify
{
	GENERATED_BODY()
	


public:
	virtual void Notify(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation) override;


public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	// false일 경우 arr_SectionNames의 0번째 인덱스로 점프함
	bool IsRandomJumpSection = false;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Random Section")
	TArray<FName> arr_SectionNames;
};