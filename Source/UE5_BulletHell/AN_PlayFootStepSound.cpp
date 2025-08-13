#include "AN_PlayFootStepSound.h"
#include "Components/SkeletalMeshComponent.h"
#include "Engine/World.h"
#include "Engine/Engine.h"
#include <DrawDebugHelpers.h>



UAN_PlayFootStepSound::UAN_PlayFootStepSound()
{
	SocketName = FName("");
	DrawDebugInfo.IsDrawDebug = false;
	DrawDebugInfo.DrawDebugTime = 1.0f;
	bPreviewIgnoreAttenuation = true;

	RayLength = 25.0f;
}

void UAN_PlayFootStepSound::Notify(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, const FAnimNotifyEventReference& EventReference)
{
	if (MeshComp->DoesSocketExist(SocketName) == false)
	{
		if (GEngine != nullptr && DrawDebugInfo.IsDrawDebug == true)
		{
			GEngine->AddOnScreenDebugMessage(-1, DrawDebugInfo.DrawDebugTime, FColor::Red, TEXT("AN_PlayFootStepSound::Notify: No Such Socket"));
		}

		return;
	}

	UWorld* World = MeshComp->GetWorld();
	if (World == nullptr) return;

	FHitResult HitResult;
	FCollisionQueryParams CollisionParams;

	FVector StartLoc;
	FVector DownVec;
	FVector EndLoc;

	StartLoc = MeshComp->GetSocketLocation(SocketName);
	DownVec = MeshComp->GetUpVector() * (-1);
	EndLoc = StartLoc + DownVec * RayLength;
	CollisionParams.AddIgnoredActor(MeshComp->GetOwner());

	bool bHit = World->LineTraceSingleByChannel
	(
		HitResult,
		StartLoc,
		EndLoc,
		ECC_Visibility,
		CollisionParams
	);

	if (bHit == false)
	{
		if (DrawDebugInfo.IsDrawDebug == true)
		{
			DrawDebugLine(World, StartLoc, EndLoc, FColor::Green, false, DrawDebugInfo.DrawDebugTime);
		}

		return;
	}
	else
	{
		if (DrawDebugInfo.IsDrawDebug == true)
		{
			DrawDebugLine(World, StartLoc, EndLoc, FColor::Red, false, DrawDebugInfo.DrawDebugTime);
		}
	}


	Super::Notify(MeshComp, Animation, EventReference);
}
