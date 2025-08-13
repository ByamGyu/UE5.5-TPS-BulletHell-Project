#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTService.h"
#include "STR_DrawDebugInfo.h"
#include "BTS_MonsterRangeAttack.generated.h"

class AAllMonsterBase;
class UAnimMontage;



UCLASS()
class UE5_BULLETHELL_API UBTS_MonsterRangeAttack : public UBTService
{
	GENERATED_BODY()
	

public:
	UBTS_MonsterRangeAttack();


protected:
	virtual void TickNode(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds) override;


public:
	UPROPERTY(EditAnywhere, BlueprintReadwrite)
	bool IsCheckEyeSight = false;

	UPROPERTY(EditAnywhere, BlueprintReadwrite)
	TArray<UAnimMontage*> arr_AttackAnimations;

	UPROPERTY(EditAnywhere, BlueprintReadwrite)
	float AnimationPlayRate;

	UPROPERTY(EditAnywhere, BlueprintReadwrite)
	FSTR_DrawDebugInfo DebugInfo;

	UPROPERTY()
	AAllMonsterBase* Owner;

	UPROPERTY()
	AActor* Target;

	UPROPERTY()
	UWorld* World;


private:
	// 눈에서 Target(Player)에게 레이를 쏴서 맞았는지 확인
	bool IsTargetIsInSight();
	void PlayMonsterAnimation();
};
