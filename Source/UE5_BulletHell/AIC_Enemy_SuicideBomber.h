#pragma once

#include "CoreMinimal.h"
#include "AIC_Base.h"
#include "AIC_Enemy_SuicideBomber.generated.h"



UCLASS()
class UE5_BULLETHELL_API AAIC_Enemy_SuicideBomber : public AAIC_Base
{
	GENERATED_BODY()
	

public:
	AAIC_Enemy_SuicideBomber();


protected:
	virtual void OnPossess(APawn* InPawn) override;
};
