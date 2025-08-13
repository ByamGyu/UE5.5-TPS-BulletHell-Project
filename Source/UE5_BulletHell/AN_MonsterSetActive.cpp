#include "AN_MonsterSetActive.h"
#include "AllMonsterBase.h"



UAN_MonsterSetActive::UAN_MonsterSetActive()
{
}

void UAN_MonsterSetActive::Notify(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation)
{
	if (MeshComp == nullptr) return;


	AAllMonsterBase* tmpCharacter = Cast<AAllMonsterBase>(MeshComp->GetOwner());
	if (tmpCharacter != nullptr)
	{
		if (IsActive == false)
		{
			tmpCharacter->SetActive(false);

			if (IsPrintDebug == true && GEngine != nullptr)
			{
				GEngine->AddOnScreenDebugMessage(-1, 3, FColor::Red, TEXT("AN_SetActive::Notify: SetActive False"));
			}
			
			return;
		}
		else
		{
			tmpCharacter->SetActive(true);

			if (IsPrintDebug == true && GEngine != nullptr)
			{
				GEngine->AddOnScreenDebugMessage(-1, 3, FColor::Red, TEXT("AN_SetActive::Notify: SetActive True"));
			}

			return;
		}
	}
}
