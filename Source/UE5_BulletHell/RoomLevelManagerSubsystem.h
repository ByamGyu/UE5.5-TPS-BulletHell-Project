#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "Engine/LevelStreamingDynamic.h"
#include "RoomLevelManagerSubsystem.generated.h"

class UObjectPoolSubsystem;



UCLASS()
class UE5_BULLETHELL_API URoomLevelManagerSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()
	

public:
	URoomLevelManagerSubsystem();

	virtual void Initialize(FSubsystemCollectionBase& Collection) override; // 생성자 이후 실행
	virtual void Deinitialize() override; // 소멸자 같은거


private:
	UPROPERTY(EditAnywhere, Category = "Sublevels")
	TArray<FString> Arr_SubLevelPaths; // 후보 맵들
	UPROPERTY(EditAnywhere, Category = "Sublevels")
	FString BossRoomPath; // 보스방 경로
	UPROPERTY()
	TArray<FString> Arr_ShuffledPaths; // 섞인 맵 순서

	UPROPERTY()
	TArray<ULevelStreamingDynamic*> Arr_LoadedSublevels;
	UPROPERTY()
	int CurIndex = 0;
	UPROPERTY()
	bool IsIncludeBossRoom = false;

	UPROPERTY()
	bool IsPrintDebug;
	

public:
	UFUNCTION(BlueprintCallable, Category = "RoomLevel")
	void AddSubLevelPath(const FString& _SubLevelPath);

	UFUNCTION(BlueprintCallable, Category = "RoomLevel")
	void GenerateSequence(int _NumofLevels, bool _IsIncludeBossRoom, bool _IsGenerateModeIsHardCodingVer);

	UFUNCTION(BlueprintCallable, Category = "RoomLevel")
	bool LoadNextSubLevel(FVector _LoadLoc, FRotator _LoadRot);
	UFUNCTION(BlueprintCallable, Category = "RoomLevel")
	bool UnloadSubLevel(int _SubLevelIdx);
	UFUNCTION(BlueprintCallable, Category = "RoomLevel")
	void UnloadAllSubLevels();

	UFUNCTION(BlueprintCallable, Category = "RoomLevel")
	void LoadNextUnLoadPrevRooms();

	UFUNCTION(BlueprintCallable, Category = "RoomLevel")
	int GetCurRoomIndex() { return CurIndex; }
};
