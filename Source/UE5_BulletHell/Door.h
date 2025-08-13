#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Door.generated.h"

class ULevelStreamingDynamic;




UCLASS()
class UE5_BULLETHELL_API ADoor : public AActor
{
	GENERATED_BODY()
	
public:
	ADoor();


protected:
	virtual void BeginPlay() override;


public:
	virtual void Tick(float DeltaTime) override;


protected:
	UPROPERTY(EditAnywhere, BlueprintReadwrite, Meta = (AllowPrivateAccess = true))
	ULevelStreamingDynamic* OwnerSubLevel;

	UPROPERTY(EditAnywhere, BlueprintReadwrite, Meta = (AllowPrivateAccess = true))
	TArray<FString> Arr_SubLevelNames;

	UPROPERTY(EditAnywhere, BlueprintReadwrite, Meta = (AllowPrivateAccess = true))
	FString MapPath_UnLoad;
	UPROPERTY(EditAnywhere, BlueprintReadwrite, Meta = (AllowPrivateAccess = true))
	FString MapPath_Load;

	UPROPERTY(EditAnywhere, BlueprintReadwrite, Meta = (AllowPrivateAccess = true))
	FVector MapLoadLoc;


public:
	UFUNCTION(BlueprintCallable, Category = "Door")
	TArray<FString> GetArrSubLevelNames();
	UFUNCTION(BlueprintCallable, Category = "Door")
	void AddSubLevel(FString _SubLevelName);
	UFUNCTION(BlueprintCallable, Category = "Door")
	void ClearArrSubLevelNames();
	UFUNCTION(BlueprintCallable, Category = "Door")
	void SetDoorLightColor(bool _CanOpen);
	UFUNCTION(BlueprintImplementableEvent)
	void SetDoorLightColor_BPCall(bool _CanOpen);

	UFUNCTION(BlueprintCallable, Category = "Door")
	void SetMapPathUnLoad(FString _MapPath);
	UFUNCTION(BlueprintCallable, Category = "Door")
	void SetMapPathLoad(FString _MapPath);

	UFUNCTION(BlueprintCallable, Category = "Door")
	void SetMapLoadLoc(FVector _MapLoadLoc);
	UFUNCTION(BlueprintCallable, Category = "Door")
	FVector GetMapLoadLoc() { return MapLoadLoc; }

	void FindAndSetMyLevelInstance();
	ULevelStreamingDynamic* GetMyLevelInstance();
};
