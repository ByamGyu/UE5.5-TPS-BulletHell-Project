#include "SubLevelManager.h"
#include "Door.h"
#include "Engine/World.h"
#include "Engine/Engine.h"
#include "Engine/GameInstance.h"
#include "RoomLevelManagerSubsystem.h"
#include "AllWeaponBase.h"
#include "AllItemBase.h"



ASubLevelManager::ASubLevelManager()
{
	PrimaryActorTick.bCanEverTick = false;
}

void ASubLevelManager::BeginPlay()
{
	Super::BeginPlay();
	

	CurRoomLevelManagerSubsystem = GetWorld()->GetGameInstance()->GetSubsystem<URoomLevelManagerSubsystem>();
}

void ASubLevelManager::SetCanUseDoor(bool _CanUse)
{
	for (int i = 0; i < Arr_Doors.Num(); i++)
	{
		ADoor* tmpDoor = Cast<ADoor>(Arr_Doors[i].DoorActor);
		if (IsValid(tmpDoor) == true)
		{
			tmpDoor->SetDoorLightColor(_CanUse);
		}
	}
}

void ASubLevelManager::SpawnClearRewards()
{
	if (Arr_SpawnableItems.Num() > 0)
	{
		int tmpInt = FMath::RandRange(0, Arr_SpawnableItems.Num() - 1);
		TSubclassOf<AAllItemBase> tmpItemClass = Arr_SpawnableItems[tmpInt];

		if (IsValid(tmpItemClass) == true)
		{
			if (IsValid(SpawnLoc_Item.SpawnPointActor) == true)
			{
				FVector tmpSpawnLoc = SpawnLoc_Item.SpawnPointActor->GetActorLocation();
				FRotator tmpRotation = SpawnLoc_Item.SpawnPointActor->GetActorRotation();

				FHitResult HitResult;
				FCollisionQueryParams QueryParams;
				QueryParams.AddIgnoredActor(this);
				bool bHit = GetWorld()->LineTraceSingleByChannel
				(
					HitResult,
					tmpSpawnLoc,
					tmpSpawnLoc + ((-1000) * GetActorUpVector()),
					ECC_Visibility,
					QueryParams
				);
				if (bHit == true)
				{
					tmpSpawnLoc = HitResult.ImpactPoint;
				}

				GetWorld()->SpawnActor<AAllItemBase>(tmpItemClass, tmpSpawnLoc, tmpRotation);
			}
		}
	}

	if (Arr_SpawnableWeapons.Num() > 0)
	{
		int tmpInt = FMath::RandRange(0, Arr_SpawnableWeapons.Num() - 1);
		TSubclassOf<AAllItemBase> tmpWeaponClass =  Arr_SpawnableWeapons[tmpInt];

		if (IsValid(tmpWeaponClass) == true)
		{
			if (IsValid(SpawnLoc_Weapon.SpawnPointActor) == true)
			{
				FVector tmpSpawnLoc = SpawnLoc_Weapon.SpawnPointActor->GetActorLocation();
				FRotator tmpRotation = SpawnLoc_Weapon.SpawnPointActor->GetActorRotation();

				FHitResult HitResult;
				FCollisionQueryParams QueryParams;
				QueryParams.AddIgnoredActor(this);
				bool bHit = GetWorld()->LineTraceSingleByChannel
				(
					HitResult,
					tmpSpawnLoc,
					tmpSpawnLoc + ((-1000) * GetActorUpVector()),
					ECC_Visibility,
					QueryParams
				);
				if (bHit == true)
				{
					tmpSpawnLoc = HitResult.ImpactPoint;
				}

				GetWorld()->SpawnActor<AAllItemBase>(tmpWeaponClass, tmpSpawnLoc, tmpRotation);
			}
		}
	}
}

void ASubLevelManager::SetIsThisSubLevelClear(bool _IsClear)
{
	IsThisSubLevelClear = _IsClear;
}

void ASubLevelManager::CallToRoomLevelManagerSubsystem_LoadNextSubLevel(FVector _LoadLoc, FRotator _LoadRot)
{
	if (CurRoomLevelManagerSubsystem == nullptr)
	{
		if (GEngine != nullptr)
		{
			GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Red, TEXT("SubLevelManager::CallToRoomLevelManagerSubsystem_LoadNextSubLevel(): CurRoomLevelManagerSubsystem Is Nullptr"));
		}

		return;
	}


	CurRoomLevelManagerSubsystem->LoadNextSubLevel(_LoadLoc, _LoadRot);
}

void ASubLevelManager::CallToRoomLevelManagerSubsystem_UnLoadSubLevel(int _SubLevelIdx)
{
	if (CurRoomLevelManagerSubsystem == nullptr)
	{
		if (GEngine != nullptr)
		{
			GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Red, TEXT("SubLevelManager::CallToRoomLevelManagerSubsystem_UnLoadSubLevel(): CurRoomLevelManagerSubsystem Is Nullptr"));
		}

		return;
	}


	CurRoomLevelManagerSubsystem->UnloadSubLevel(_SubLevelIdx);
}

void ASubLevelManager::CallToRoomLevelManagerSubsystem_LoadNextUnLoadPrevRooms()
{
	if (CurRoomLevelManagerSubsystem == nullptr)
	{
		if (GEngine != nullptr)
		{
			GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Red, TEXT("SubLevelManager::CallToRoomLevelManagerSubsystem_LoadNextUnLoadPrevRooms(): CurRoomLevelManagerSubsystem Is Nullptr"));
		}

		return;
	}


	CurRoomLevelManagerSubsystem->LoadNextUnLoadPrevRooms();
}