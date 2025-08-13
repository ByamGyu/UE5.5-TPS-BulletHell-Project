#include "AllItemBase.h"
#include "AC_AllBuffBase.h"
#include "AllWeaponBase.h"
#include "PlayerCharacter.h"
#include "Engine/DataTable.h"
#include "STR_ItemInfo.h"



AAllItemBase::AAllItemBase()
{
	PrimaryActorTick.bCanEverTick = false;


	Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh1"));
	Mesh->SetRelativeScale3D(FVector(1.0f, 1.0f, 1.0f));
	Mesh->SetRelativeRotation(FRotator(0.0f, 0.0f, -90.0f));
	SetRootComponent(Mesh);
}

void AAllItemBase::BeginPlay()
{
	Super::BeginPlay();


	static const FSoftObjectPath Path(TEXT("/Game/MyFolder/DataTables/DT_ItemInfo"));
	DT_ItemInfo = Cast<UDataTable>(StaticLoadObject(UDataTable::StaticClass(), nullptr, *Path.ToString()));
	if (!DT_ItemInfo && GEngine)
	{
		GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Red, TEXT("AllItemBase::BeginPlay: Failed to load DT_ItemInfo"));
	}

	// 일정 시간 이후 액터 파괴하도록 타이머 설정
	TimerHandleFun_RunDestroyItem();

	// 정보 가져오는건 BP에서 하기
}

void AAllItemBase::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void AAllItemBase::TimerHandleFun_RunDestroyItem()
{
	GetWorld()->GetTimerManager().SetTimer
	(
		TimerHandle_DestroyTimer,
		this,
		&AAllItemBase::DestroyItem,
		DestroyTime,
		false
	);
}

void AAllItemBase::DestroyItem()
{
	GetWorldTimerManager().ClearTimer(TimerHandle_DestroyTimer);

	Destroy();
}

void AAllItemBase::ItemUse(AActor* _PlayerCharacter)
{
	//if (GEngine != nullptr)
	//{
	//	GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Cyan, FString::Printf(TEXT("AAllItemBase::ItemUse(): Use Item Name: %s"), *UI_ItemName.ToString()));
	//}

	if (IsValid(_PlayerCharacter))
	{
		APlayerCharacter* tmpPlayer = Cast<APlayerCharacter>(_PlayerCharacter);
		if (tmpPlayer != nullptr)
		{
			// 아이템이 소비형 아이템이면
			if (ItemType == EITEM_TYPE::CONSUMABLE)
			{
				float RecoverHPValue = ItemUseInfo.Recover_HPRatioValue;
				int AddMaxHPValue = ItemUseInfo.Add_MaxHPChangeValue;
				float AddMaxMoveSpeedPercentValue = ItemUseInfo.Add_MaxMoveSpeedPercentValue;
				float DamagePercentValue = ItemUseInfo.Add_DamagePercentValue;
				
				// 체력 관련 아이템 로직
				tmpPlayer->UpdateHPRatio();
				float tmpCurHPRatio = tmpPlayer->GetHPRatio();
				int tmpMaxHP = tmpPlayer->GetMaxHP();

				// % 단위로 계산
				float tmpHPRatio = tmpCurHPRatio + RecoverHPValue;
				if (tmpHPRatio > 1.0f) tmpHPRatio = 1.0f;
				else if (tmpHPRatio < 0.0f) tmpHPRatio = 0.0f;

				// 아이템 소비로 변하는 최종 체력 계산
				int ChangedHP = (int)(tmpMaxHP * tmpHPRatio);

				// 체력 변경 및 UI 업데이트
				tmpPlayer->SetCurHP(ChangedHP);
				tmpPlayer->UpdateHPRatio();
				tmpPlayer->UIHPBarUpdate();

				//GEngine->AddOnScreenDebugMessage(-1, 10, FColor::Red, TEXT("tmpCurHPRatio: ") + FString::SanitizeFloat(tmpCurHPRatio));
				//GEngine->AddOnScreenDebugMessage(-1, 10, FColor::Red, TEXT("tmpMaxHP: ") + FString::FromInt(tmpMaxHP));
				//GEngine->AddOnScreenDebugMessage(-1, 10, FColor::Red, TEXT("RecoverHPValue: ") + FString::SanitizeFloat(RecoverHPValue));
				//GEngine->AddOnScreenDebugMessage(-1, 10, FColor::Red, TEXT("tmpHPRatio: ") + FString::SanitizeFloat(tmpHPRatio));
				//GEngine->AddOnScreenDebugMessage(-1, 10, FColor::Red, TEXT("ChangedHP: ") + FString::FromInt(ChangedHP));			
			}
			// 아이템이 버프형 아이템이면
			else if (ItemType == EITEM_TYPE::BUFF)
			{
				float BuffTime = ItemUseInfo.Time_BuffDuration;
				float DamagePercentValue = ItemUseInfo.Add_DamagePercentValue;
				float DefensivePercentValue = ItemUseInfo.Add_DefensivePercentValue;
				float AddMaxMoveSpeedPercentValue = ItemUseInfo.Add_MaxMoveSpeedPercentValue;
				float AddAttackSpeedRatio = ItemUseInfo.Add_AttackSpeedPercentValue;
				bool IsBuff = ItemUseInfo.Effect_IsBuff;
				

				// tmpPlayer에게 컴포넌트 소유자 설정하기
				UAC_AllBuffBase* tmpBuffAC = NewObject<UAC_AllBuffBase>
				(
					tmpPlayer, 
					UAC_AllBuffBase::StaticClass(), 
					NAME_None
				);
				if (IsValid(tmpBuffAC) == true)
				{
					tmpBuffAC->SetOwnerCharacter(tmpPlayer);
					tmpBuffAC->SetBuffDuration(BuffTime);

					tmpBuffAC->AddBuffData(EBUFFTYPE::DAMAGERATIO, DamagePercentValue, IsBuff);
					tmpBuffAC->AddBuffData(EBUFFTYPE::DEFENSERATIO, DefensivePercentValue, IsBuff);
					tmpBuffAC->AddBuffData(EBUFFTYPE::MOVEMENTSPEED, AddMaxMoveSpeedPercentValue, IsBuff);
					tmpBuffAC->AddBuffData(EBUFFTYPE::ATTACKSPEEDRATIO, AddAttackSpeedRatio, IsBuff);

					tmpBuffAC->SetOwnerCharacter(tmpPlayer);
					tmpPlayer->AddInstanceComponent(tmpBuffAC);
					tmpBuffAC->RegisterComponent();
					tmpBuffAC->Activate(true);
					tmpBuffAC->ActiveBuffs();
				}
			}
			// 아이템이 장비형 아이템이면
			else if (ItemType == EITEM_TYPE::EQUIPMENT)
			{
				if (IsValid(WeaponClassInfo))
				{
					tmpPlayer->EquipWeapon(WeaponClassInfo);
				}
			}
		}
		else
		{
			if (GEngine != nullptr) GEngine->AddOnScreenDebugMessage(-1, 1, FColor::Red, TEXT("AAllItemBase::ItemUse: tmpPlayer Is nullptr"));
		}
	}
	else
	{
		if (GEngine != nullptr) if (GEngine != nullptr) GEngine->AddOnScreenDebugMessage(-1, 1, FColor::Red, TEXT("AAllItemBase::ItemUse: _PlayerCharacter Is Not Valid"));
	}
	

	// 사용했으면 아이템 액터는 파괴
	if (IsValid(_PlayerCharacter))
	{
		DestroyItem();
	}
}

void AAllItemBase::ItemEquip(AActor* _PlayerCharacter)
{
	if (GEngine != nullptr)
	{
		GEngine->AddOnScreenDebugMessage(
			-1, 5.f, FColor::Cyan,
			FString::Printf(TEXT("AAllItemBase::ItemEquip(): Use Equipped Item Name: %s"), *UI_ItemName.ToString())
		);
	}


	// 사용했으면 아이템 액터는 파괴
	if (IsValid(_PlayerCharacter))
	{
		DestroyItem();
	}
}

void AAllItemBase::SetItemData(FDataTableRowHandle _DTRowHandle)
{
	FDataTableRowHandle tmpHandle = _DTRowHandle;
	const UDataTable* DT = tmpHandle.DataTable.Get();
	const FName RowName = tmpHandle.RowName;

	if (DT == nullptr)
	{
		if (GEngine != nullptr)
		{
			GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Cyan,	FString::Printf(TEXT("AAllItemBase::SetItemData(): DT Is Nullptr")));
		}

		return;
	}

	// DT_ItemInfo에서 정보 찾아오기
	FSTR_ItemInfo* tmpItemInfo = DT->FindRow<FSTR_ItemInfo>(RowName, FString(""));
	ItemID = tmpItemInfo->Name_ItemName;
	ItemType = tmpItemInfo->Type_ItemType;
	Mesh->SetStaticMesh(tmpItemInfo->Mesh_ItemActorMesh);
	UI_ItemName = FText::FromName(tmpItemInfo->Name_ItemName);
	UI_Description = tmpItemInfo->ItemDesc;
	UI_ItemInfoItemDesc = tmpItemInfo->ItemDesc;
	UI_IconPath = tmpItemInfo->IconPath_UIItemImage;

	ItemUseInfo = tmpItemInfo->ItemUseInfo;
	WeaponClassInfo = tmpItemInfo->WeaponClass;
}

void AAllItemBase::SetDestroyTime(int _DestroyTime)
{
	if (_DestroyTime < 0) _DestroyTime = 0;

	DestroyTime = _DestroyTime;
}

void AAllItemBase::UpdateUIITemInfos()
{
	UpdateUIItemInfos_BPCall();
}
