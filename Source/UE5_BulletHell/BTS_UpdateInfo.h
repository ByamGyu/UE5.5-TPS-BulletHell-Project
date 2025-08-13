#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTService.h"
#include "BTS_UpdateInfo.generated.h"



UCLASS()
class UE5_BULLETHELL_API UBTS_UpdateInfo : public UBTService
{
	GENERATED_BODY()
	

public:
	UBTS_UpdateInfo();


protected:
	virtual void TickNode(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds) override;
};
