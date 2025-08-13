#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerState.h"
#include "MyPlayerState.generated.h"



UCLASS()
class UE5_BULLETHELL_API AMyPlayerState : public APlayerState
{
	GENERATED_BODY()
	

public:
	AMyPlayerState();


public:
	UFUNCTION(BlueprintCallable, Category = "PlayerState")
	void AddScore(int32 _Value);
};
