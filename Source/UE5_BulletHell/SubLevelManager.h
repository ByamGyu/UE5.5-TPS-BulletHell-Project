#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "STR_DoorInfo.h"
#include "AllItemBase.h"
#include "AllWeaponBase.h"
#include "STR_RoomSpawnInfo.h"
#include "SubLevelManager.generated.h"

class URoomLevelManagerSubsystem;




UCLASS()
class UE5_BULLETHELL_API ASubLevelManager : public AActor
{
	GENERATED_BODY()
	

public:
	ASubLevelManager();


protected:
	virtual void BeginPlay() override;


protected:
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	URoomLevelManagerSubsystem* CurRoomLevelManagerSubsystem;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<FSTR_DoorInfo> Arr_Doors;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool IsThisSubLevelClear;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<TSubclassOf<AAllItemBase>> Arr_SpawnableItems;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<TSubclassOf<AAllItemBase>> Arr_SpawnableWeapons;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FSTR_RoomSpawnInfo SpawnLoc_Item;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FSTR_RoomSpawnInfo SpawnLoc_Weapon;


public:
	UFUNCTION(BlueprintCallable)
	void SetCanUseDoor(bool _CanUse);
	UFUNCTION(BlueprintCallable)
	void SpawnClearRewards();

	UFUNCTION(BlueprintCallable)
	void SetIsThisSubLevelClear(bool _IsClear);
	UFUNCTION(BlueprintCallable)
	bool GetIsThisSubLevelClear() { return IsThisSubLevelClear; }

	UFUNCTION(BlueprintCallable)
	void CallToRoomLevelManagerSubsystem_LoadNextSubLevel(FVector _LoadLoc, FRotator _LoadRot);
	UFUNCTION(BlueprintCallable)
	void CallToRoomLevelManagerSubsystem_UnLoadSubLevel(int _SubLevelIdx);
	UFUNCTION(BlueprintCallable)
	void CallToRoomLevelManagerSubsystem_LoadNextUnLoadPrevRooms();
};
