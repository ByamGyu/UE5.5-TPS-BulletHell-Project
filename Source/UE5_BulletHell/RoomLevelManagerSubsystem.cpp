#include "RoomLevelManagerSubsystem.h"
#include "Kismet/GameplayStatics.h"
#include "Engine/Engine.h"
#include "Engine/LevelStreamingDynamic.h"



URoomLevelManagerSubsystem::URoomLevelManagerSubsystem()
{
	// 디버그 메시지 출력 여기서 조절할 것
	IsPrintDebug = false;
}

void URoomLevelManagerSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);


	CurIndex = 0;
	BossRoomPath = FString("/Game/MyFolder/Maps/SubLevelBoss1");
}

void URoomLevelManagerSubsystem::Deinitialize()
{
	UnloadAllSubLevels();


	Super::Deinitialize();
}

void URoomLevelManagerSubsystem::AddSubLevelPath(const FString& _SubLevelPath)
{
	Arr_SubLevelPaths.Add(_SubLevelPath);


	if (GEngine != nullptr && IsPrintDebug == true)
	{
		GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Red, FString::Printf(TEXT("AddSubLevelPath: %s"), *_SubLevelPath));
	}
}

void URoomLevelManagerSubsystem::GenerateSequence(int _NumofLevels, bool _IsIncludeBossRoom, bool _IsGenerateModeIsHardCodingVer)
{
	// 랜덤 맵 생성
	if (_IsGenerateModeIsHardCodingVer == false)
	{
		if (Arr_ShuffledPaths.Num() > _NumofLevels)
		{
			Arr_ShuffledPaths.SetNum(_NumofLevels);
		}

		for (int i = 0; i < _NumofLevels; i++)
		{
			int MaxNum = Arr_SubLevelPaths.Num();
			int seed = FPlatformTime::Cycles();
			int tmpnum = FMath::RandRange(0, MaxNum - 1);

			Arr_ShuffledPaths.Add(Arr_SubLevelPaths[tmpnum]);
		}

		CurIndex = 0;


		if (_IsIncludeBossRoom == true)
		{
			IsIncludeBossRoom = true;
			Arr_ShuffledPaths.Add(BossRoomPath);
		}
	}
	// 하드코딩된 맵 생성 모드 (연출용)
	else if(_IsGenerateModeIsHardCodingVer == true)
	{
		int MaxNum = Arr_SubLevelPaths.Num();		

		// 맵 목록만큼 차례로 넣기
		for (int i = 0; i < MaxNum; i++)
		{
			Arr_ShuffledPaths.Add(Arr_SubLevelPaths[i]);
		}

		// 나머지 2개는 랜덤
		for (int i = 0; i < 2; i++)
		{
			int seed = FPlatformTime::Cycles();
			int tmpnum = FMath::RandRange(0, MaxNum - 1);

			Arr_ShuffledPaths.Add(Arr_SubLevelPaths[tmpnum]);
		}

		CurIndex = 0;


		if (_IsIncludeBossRoom == true)
		{
			IsIncludeBossRoom = true;
			Arr_ShuffledPaths.Add(BossRoomPath);
		}
	}


	if (GEngine != nullptr && IsPrintDebug == true)
	{
		GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Yellow, FString::Printf(TEXT("RoomLevelManagerSubsystemSequence::GenerateSequence(): generated: %d stages%s"), _NumofLevels, _IsIncludeBossRoom ? TEXT(" + BossRoom") : TEXT("")));
	}
}

bool URoomLevelManagerSubsystem::LoadNextSubLevel(FVector _LoadLoc, FRotator _LoadRot)
{
	if (IsIncludeBossRoom == true)
	{
		if (CurIndex >= Arr_ShuffledPaths.Num() + 1)
		{
			if (GEngine != nullptr && IsPrintDebug == true)
			{
				GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Red, TEXT("RoomLevelManagerSubsystem::LoadNextSubLevel() All SubLevel Called"));	
			}

			return false;
		}
	}
	else
	{
		if (CurIndex >= Arr_ShuffledPaths.Num())
		{
			if (GEngine != nullptr && IsPrintDebug == true)
			{
				GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Red, TEXT("RoomLevelManagerSubsystem::LoadNextSubLevel() All SubLevel Called"));				
			}

			return false;
		}
	}
	

	const FString& LevelPath = Arr_ShuffledPaths[CurIndex];
	bool IsSuccess = false;

	FVector LoadLocation = _LoadLoc;
	FRotator LoadRotation = _LoadRot;

	ULevelStreamingDynamic* tmpStreaming = ULevelStreamingDynamic::LoadLevelInstance
	(
		GetWorld(),
		LevelPath,
		LoadLocation,
		LoadRotation,
		IsSuccess
	);

	if (IsSuccess == true && tmpStreaming != nullptr)
	{
		Arr_LoadedSublevels.Add(tmpStreaming);
		if (GEngine != nullptr && IsPrintDebug == true)
		{
			GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Red, FString::Printf(TEXT("Loaded sublevel [%d]: %s"), CurIndex, *LevelPath));
		}
	}
	else
	{
		if (GEngine != nullptr && IsPrintDebug == true)
		{
			GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Red, TEXT("RoomLevelManagerSubsystem::LoadNextSubLevel() Load SubLevel Fail"));
		}

		return false;
	}

	CurIndex++;


	return true;
}

bool URoomLevelManagerSubsystem::UnloadSubLevel(int _SubLevelIdx)
{
	if (_SubLevelIdx < 0 || _SubLevelIdx >= Arr_LoadedSublevels.Num())
	{
		if (GEngine != nullptr && IsPrintDebug == true)
		{
			GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Red, FString::Printf(TEXT("RoomLevelManagerSubsystem::UnloadSubLevel() [%d] Is Not In Range"), _SubLevelIdx));
		}

		return false;
	}

	ULevelStreamingDynamic* tmpStreaming = Arr_LoadedSublevels[_SubLevelIdx];
	if (tmpStreaming != nullptr)
	{
		tmpStreaming->SetShouldBeVisible(false);
		tmpStreaming->SetShouldBeLoaded(false);
		tmpStreaming->SetIsRequestingUnloadAndRemoval(true);


		// RemoveAt 사용하지 말 것: 이러면 해당 인덱스가 지워지고 원소들이 앞으로 당겨져서 문제가 생기기 때문에
		//Arr_LoadedSublevels.RemoveAt(_SubLevelIdx);
		Arr_LoadedSublevels[_SubLevelIdx] = nullptr;


		if (GEngine != nullptr && IsPrintDebug == true)
		{
			GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Red, FString::Printf(TEXT("RoomLevelManagerSubsystem::UnloadSubLevel(): Unloaded SubLevel_[%d]"), _SubLevelIdx));
		}
	}

	return true;
}

void URoomLevelManagerSubsystem::UnloadAllSubLevels()
{
	for (int i = 0; i < Arr_LoadedSublevels.Num(); i++)
	{
		ULevelStreamingDynamic* tmpStreaming = Arr_LoadedSublevels[i];
		if (tmpStreaming != nullptr)
		{
			tmpStreaming->SetShouldBeVisible(false);
			tmpStreaming->SetShouldBeLoaded(false);
			tmpStreaming->SetIsRequestingUnloadAndRemoval(true);
		}
	}

	Arr_LoadedSublevels.Empty();
	CurIndex = 0;

	if (GEngine != nullptr && IsPrintDebug == true)
	{
		GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Red, TEXT("RoomLevelManagerSubsystem::UnloadAllSubLevels() UnLoad All SubLevels"));
	}
}

void URoomLevelManagerSubsystem::LoadNextUnLoadPrevRooms()
{
	int PrevIndex = CurIndex;
	CurIndex++;

	// 다음 방 로드 먼저
	bool IsLoaded = LoadNextSubLevel(FVector::ZeroVector, FRotator::ZeroRotator);
	if (IsLoaded == false)
	{
		CurIndex = PrevIndex;

		if (GEngine != nullptr && IsPrintDebug == true)
		{
			GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Red, TEXT("RoomLevelManagerSubsystem::LoadNextUnLoadPrevRooms() Load Next Level Fail"));
		}

		return;
	}
	
	IsLoaded = UnloadSubLevel(PrevIndex);
	if (IsLoaded == false)
	{
		CurIndex = PrevIndex;

		if (GEngine != nullptr && IsPrintDebug == true)
		{
			GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Red, TEXT("RoomLevelManagerSubsystem::LoadNextUnLoadPrevRooms() UnLoad Prev Level Fail"));
		}

		return;
	}
}
