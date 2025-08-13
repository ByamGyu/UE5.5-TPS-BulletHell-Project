#pragma once

#include "CoreMinimal.h"
#include "AIC_Base.h"
#include "AIC_Turret1.generated.h"



UCLASS()
class UE5_BULLETHELL_API AAIC_Turret1 : public AAIC_Base
{
	GENERATED_BODY()
	

public:
	AAIC_Turret1();
	virtual void OnPossess(APawn* InPawn) override;
};
