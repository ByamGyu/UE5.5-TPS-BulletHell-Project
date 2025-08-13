#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimNotifies/AnimNotify.h"

#include "AllCharacterBase.h"

#include "AN_SetCollisionOptions.generated.h"



UCLASS()
class UE5_BULLETHELL_API UAN_SetCollisionOptions : public UAnimNotify
{
	GENERATED_BODY()
	

public:
	UAN_SetCollisionOptions();


protected:
	virtual void Notify(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation) override;


public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool IsEnableCollision = false;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool IsEnableGravity = true;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float ResetAfterTime = 0.0f;
	

private:
	UPROPERTY()
	AAllCharacterBase* Owner;
};
