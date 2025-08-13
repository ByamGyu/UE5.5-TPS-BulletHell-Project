#include "ANS_AMJumpToSection.h"
#include "Animation/AnimInstance.h"
#include "Animation/AnimMontage.h"
#include "Components/SkeletalMeshComponent.h"



void UANS_AMJumpToSection::NotifyBegin(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, float TotalDuration, const FAnimNotifyEventReference& EventReference)
{
	if (MeshComp == nullptr) return;
	if (arr_SectionNames.Num() == 0)
	{
		//if (GEngine != nullptr) GEngine->AddOnScreenDebugMessage(-1, 3, FColor::Red, TEXT("ANS_AMJumpToSection::Notify: arr_SectionNames Size Is 0"));
		return;
	}

	UAnimInstance* tmpAnimInstance = MeshComp->GetAnimInstance();
	if (tmpAnimInstance == nullptr)
	{
		//if (GEngine != nullptr) GEngine->AddOnScreenDebugMessage(-1, 3, FColor::Red, TEXT("ANS_AMJumpToSection::Notify: No AnimInstance"));
		return;
	}

	// 현재 재생 중인 몽타주 찾기
	UAnimMontage* tmpAM = tmpAnimInstance->GetCurrentActiveMontage();
	if (tmpAM == nullptr)
	{
		//if (GEngine != nullptr) GEngine->AddOnScreenDebugMessage(-1, 3, FColor::Red, TEXT("ANS_AMJumpToSection::Notify: No Current Active Montage"));
		return;
	}
	else
	{
		//if (GEngine != nullptr) GEngine->AddOnScreenDebugMessage(-1, 3, FColor::Red, TEXT("ANS_AMJumpToSection::Notify: No Current Active Montage") + tmpAM->GetName());
	}


	if (IsRandomJumpSection == true)
	{
		// 랜덤 섹션 선택
		int RandIndex = FMath::RandRange(0, arr_SectionNames.Num() - 1);
		FName tmpSectionName = arr_SectionNames[RandIndex];

		if (tmpAM->IsValidSectionName(tmpSectionName))
		{
			tmpAnimInstance->Montage_JumpToSection(tmpSectionName, tmpAM);
		}
		else
		{
			//if (GEngine != nullptr) GEngine->AddOnScreenDebugMessage(-1, 3, FColor::Red, TEXT("AN_AMJumpToSection::Notify: Not Valid SectionName"));
			return;
		}
	}
	else
	{
		tmpAnimInstance->Montage_JumpToSection(arr_SectionNames[0]);
	}
}

void UANS_AMJumpToSection::NotifyTick(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, float FrameDeltaTime, const FAnimNotifyEventReference& EventReference)
{
}

void UANS_AMJumpToSection::NotifyEnd(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, const FAnimNotifyEventReference& EventReference)
{
}
