#include "AN_StopAnimation.h"
#include "AllCharacterBase.h"
#include "Animation/AnimInstance.h"



UAN_StopAnimation::UAN_StopAnimation()
{

}

void UAN_StopAnimation::Notify(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation)
{
	Super::Notify(MeshComp, Animation);


	AAllCharacterBase* tmpOwner = Cast<AAllCharacterBase>(MeshComp->GetOwner());
	if (tmpOwner != nullptr)
	{
		Owner = tmpOwner;
	}
	else return;

	UAnimInstance* tmpAnim = MeshComp->GetAnimInstance();
	if (tmpAnim != nullptr)
	{
		OwerAnimInst = tmpAnim;
	}
	else return;


	OwerAnimInst->Montage_Stop(BlendOutTime);

	// 영원히 애니메이션을 정지시키고 싶을 경우
	if (IsStopEternally == true)
	{
		MeshComp->bPauseAnims = true; // 애니메이션 완전 정지
	}
}
