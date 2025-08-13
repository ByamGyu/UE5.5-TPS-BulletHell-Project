#include "Door.h"

#include "Engine/LevelStreaming.h"
#include "Engine/LevelStreamingDynamic.h"
#include "Engine/World.h"
#include "Engine/Level.h"
#include "UObject/Package.h"
#include "Engine/Engine.h"



ADoor::ADoor()
{
	PrimaryActorTick.bCanEverTick = false;

}

void ADoor::BeginPlay()
{
	Super::BeginPlay();	
}

void ADoor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

TArray<FString> ADoor::GetArrSubLevelNames()
{
	return Arr_SubLevelNames;
}

void ADoor::AddSubLevel(FString _SubLevelName)
{
	Arr_SubLevelNames.AddUnique(_SubLevelName);
}

void ADoor::ClearArrSubLevelNames()
{
	Arr_SubLevelNames.Empty();
}

void ADoor::SetDoorLightColor(bool _CanOpen)
{
	SetDoorLightColor_BPCall(_CanOpen);
}

void ADoor::SetMapPathUnLoad(FString _MapPath)
{
	MapPath_UnLoad = _MapPath;
}

void ADoor::SetMapPathLoad(FString _MapPath)
{
	MapPath_Load = _MapPath;
}

void ADoor::SetMapLoadLoc(FVector _MapLoadLoc)
{
	MapLoadLoc = _MapLoadLoc;
}

void ADoor::FindAndSetMyLevelInstance()
{
   
}

ULevelStreamingDynamic* ADoor::GetMyLevelInstance()
{
	return nullptr;
}
