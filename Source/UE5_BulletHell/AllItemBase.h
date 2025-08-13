#pragma once

#include "EngineMinimal.h"
#include "GameFramework/Actor.h"
#include "define.h"
#include "Engine/DataTable.h"
#include "STR_ItemUseInfo.h"
#include "STR_ItemEquipInfo.h"
#include "AllItemBase.generated.h"

class AAllWeaponBase;



UCLASS()
class UE5_BULLETHELL_API AAllItemBase : public AActor
{
	GENERATED_BODY()


public:
	AAllItemBase();


protected:
	virtual void BeginPlay() override;


public:
	virtual void Tick(float DeltaTime) override;


protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UDataTable* DT_ItemInfo;

	// DT 정보들
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ItemInfo")
	FName ItemID; // DT에서 정보 찾을 때 사용
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ItemInfo")
	EITEM_TYPE ItemType;	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ItemInfo")
	UStaticMeshComponent* Mesh;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ItemInfo")
	FText UI_ItemName;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ItemInfo")
	FText UI_Description;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ItemInfo")
	FText UI_ItemInfoItemDesc;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ItemInfo")
	FString UI_IconPath;
	// (유지 시간, HP 변화 관련, 속도 변화 관련, 대미지 변화 관련)
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ItemInfo")
	FSTR_ItemUseInfo ItemUseInfo; 
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ItemInfo")
	TSubclassOf<AAllWeaponBase> WeaponClassInfo;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ItemInfo")
	FDataTableRowHandle ItemRowHandle;



	// 기타 설정
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ItemInfo")
	int DestroyTime = 300; // 5분
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ItemInfo")
	FTimerHandle TimerHandle_DestroyTimer;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ItemInfo")
	bool CanInteract = true;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ItemInfo")
	bool CanPressE;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ItemInfo")
	bool CanHitVisible;


private:
	void TimerHandleFun_RunDestroyItem();
	void DestroyItem();


public:
	UFUNCTION(BlueprintCallable)
	virtual void ItemUse(AActor* _PlayerCharacter);
	UFUNCTION(BlueprintCallable)
	virtual void ItemEquip(AActor* _PlayerCharacter);

	void SetItemData(FDataTableRowHandle _DTRowHandle);
	FDataTableRowHandle GetItemRowHandle() { return ItemRowHandle; }

	FText GetUIItemName() { return UI_ItemName; }
	FText GetUIDescription() { return UI_Description; }
	FText GetUIItemInfoItemDesc() { return UI_ItemInfoItemDesc; }
	FString GetUIIconPath() { return UI_IconPath; }
	FSTR_ItemUseInfo GetItemUseInfo() { return ItemUseInfo; }

	void SetDestroyTime(int _DestroyTime);
	int GetDestroyTime() { return DestroyTime; }

	void SetCanInteract(bool _Value) { CanInteract = _Value; }
	bool GetCanInteract() { return CanInteract; }
	void SetCanPressE(bool _Value) { CanPressE = _Value; }
	bool GetCanPressE() { return CanPressE; }
	void SetCanHitVisible(bool _Value) { CanHitVisible = _Value; }
	bool GetCanHitVisible() { return CanHitVisible; }

	void UpdateUIITemInfos();
	UFUNCTION(BlueprintImplementableEvent)
	void UpdateUIItemInfos_BPCall();
};
