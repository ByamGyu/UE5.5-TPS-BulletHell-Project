#pragma once

#include "CoreMinimal.h"
#include "AIC_Base.h"
#include "AIC_Enemy_Siege1.generated.h"



UCLASS()
class UE5_BULLETHELL_API AAIC_Enemy_Siege1 : public AAIC_Base
{
	GENERATED_BODY()
	

public:
	AAIC_Enemy_Siege1();


protected:
	virtual void OnPossess(APawn* InPawn) override;
};
