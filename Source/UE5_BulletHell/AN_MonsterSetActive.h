#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimNotifies/AnimNotify.h"
#include "AN_MonsterSetActive.generated.h"



UCLASS()
class UE5_BULLETHELL_API UAN_MonsterSetActive : public UAnimNotify
{
	GENERATED_BODY()
	


public:
	UAN_MonsterSetActive();


public:
	virtual void Notify(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation) override;


public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool IsActive = false;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool IsPrintDebug = false;
};
