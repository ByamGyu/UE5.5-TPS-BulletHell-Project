#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "AIC_Base.generated.h"

class UBehaviorTree;
class UBlackboardData;



UCLASS()
class UE5_BULLETHELL_API AAIC_Base : public AAIController
{
	GENERATED_BODY()
	


public:
	AAIC_Base();
	virtual void OnPossess(APawn* InPawn) override;
	virtual void OnUnPossess() override;


protected:
	UPROPERTY()
	UBehaviorTree* BT;
	UPROPERTY()
	UBlackboardData* BB;


public:
	UBlackboardData* GetBB() { return BB; }
	UBehaviorTree* GetBT() { return BT; }


public:
	static const FName IsActiveKey;
	static const FName HomePosKey;
	static const FName MoveLocKey;
	static const FName PatrolLocKey;
	static const FName TargetKey;
	static const FName PercentKey;
	static const FName CurStateKey;
	static const FName CurPhaseKey;
	static const FName IsFocusTargetKey;
	static const FName ObstacleKey;
	static const FName EQSLocKey;
};
