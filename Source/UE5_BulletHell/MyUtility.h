#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "MyUtility.generated.h"



UCLASS(Blueprintable)
class UE5_BULLETHELL_API UMyUtility : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()
	

public:
	UFUNCTION(BlueprintCallable, Category = "MyUtility")
	static UTexture2D* LoadTexture2DFromPath(const FString& _Path, bool _PrintDebug);
};
