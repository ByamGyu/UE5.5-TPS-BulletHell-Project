#include "MyUtility.h"
#include <Engine/Engine.h>
#include "Engine/Texture2D.h"



UTexture2D* UMyUtility::LoadTexture2DFromPath(const FString& _Path, bool _PrintDebug)
{
	if (_Path.IsEmpty())
	{
		if (IsValid(GEngine) && _PrintDebug == true)
		{
			GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Red, TEXT("UMyUtility::LoadTexture2DFromPath: _Path Is Not Exist"));
		}

		return nullptr;
	}

	UObject* tmpObj = StaticLoadObject(UTexture2D::StaticClass(), nullptr, *_Path);
	return Cast<UTexture2D>(tmpObj);
}
