#pragma once

#include "CoreMinimal.h"
#include "AIC_Base.h"
#include "AIC_Enemy_Boss_Final.generated.h"



UCLASS()
class UE5_BULLETHELL_API AAIC_Enemy_Boss_Final : public AAIC_Base
{
	GENERATED_BODY()
	

public:
	AAIC_Enemy_Boss_Final();


protected:
	virtual void OnPossess(APawn* InPawn) override;
};
