#include "ANS_EnemyCharacterMeleeAttack.h"
#include "PlayerCharacter.h"



UANS_EnemyCharacterMeleeAttack::UANS_EnemyCharacterMeleeAttack()
{
	DamageMultiply = 1.0f;

	DrawDebugInfo.IsDrawDebug = false;
	DrawDebugInfo.DrawDebugTime = 0.2f;

	CollisionInterpolationData.IsUseCollisionInterpolation = false;
	CollisionInterpolationData.InterpolationNum = 0;
}

void UANS_EnemyCharacterMeleeAttack::NotifyBegin(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, float TotalDuration)
{
	arr_HittedActorInfo.Empty();
	arr_SocketLocDatas.Empty();
	Owner = nullptr;


	AAllMonsterBase* tmpOwner = Cast<AAllMonsterBase>(MeshComp->GetOwner());
	if (tmpOwner != nullptr)
	{
		Owner = tmpOwner;
		OwnerDamage = Owner->GetDamage();
	}

	World = MeshComp->GetWorld();
}

void UANS_EnemyCharacterMeleeAttack::NotifyTick(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, float FrameDeltaTime)
{
	// 틱마다 비워주기
	arr_SocketLocDatas.Empty();


	// 피격 당한 액터들 초기화 시간 확인하고 계산하기
	if (arr_HittedActorInfo.IsEmpty() == false)
	{
		for (int i = 0; i < arr_HittedActorInfo.Num(); i++)
		{
			float tmpTime = arr_HittedActorInfo[i].TimeAfterHit;

			if (tmpTime >= ReHitableTime)
			{
				arr_HittedActorInfo.RemoveAt(i);
			}
			else
			{
				arr_HittedActorInfo[i].TimeAfterHit += FrameDeltaTime;
			}
		}
	}

	// 현재 애니메이션 프레임 기준 위치 정보 및 콜리전 두께 정보 가져오기
	if (Owner != nullptr)
	{
		FSTR_MeleeAttackSocketLocationInfo tmpLocInfo;

		for (int i = 0; i < arr_SocketDatas.Num(); i++)
		{
			tmpLocInfo.SocketLoc_Start = MeshComp->GetSocketLocation(arr_SocketDatas[i].SocketName_Start);
			tmpLocInfo.SocketLoc_End = MeshComp->GetSocketLocation(arr_SocketDatas[i].SocketName_End);

			tmpLocInfo.Collision_Radius = arr_SocketDatas[i].Collision_Radius;

			arr_SocketLocDatas.Add(tmpLocInfo);
		}
	}

	FSTR_MeleeAttackSocketLocationInfo tmpInfo;
	FVector tmpStartLoc;
	FVector tmpEndLoc;
	FVector tmpCapsuleDir;
	float tmpRadius;
	float tmpHalfHeight;
	FCollisionShape tmpShape;
	FCollisionQueryParams tmpParam;
	tmpParam.AddIgnoredActor(Owner);


	// 콜리전 보간 피격 판정 수행
	if (CollisionInterpolationData.IsUseCollisionInterpolation == true &&
		CollisionInterpolationData.InterpolationNum >= 1 &&
		arr_PrevSocketLocDatas.Num() == arr_SocketLocDatas.Num())
	{
		for (int i = 0; i < arr_SocketLocDatas.Num(); i++)
		{
			FVector Interpol_PrevStartLoc = arr_PrevSocketLocDatas[i].SocketLoc_Start;
			FVector Interpol_PrevEndLoc = arr_PrevSocketLocDatas[i].SocketLoc_End;

			FVector Interpol_CurStartLoc = arr_SocketLocDatas[i].SocketLoc_Start;
			FVector Interpol_CurEndLoc = arr_SocketLocDatas[i].SocketLoc_End;

			for (int j = 1; j <= CollisionInterpolationData.InterpolationNum; j++)
			{
				float tmpAlpha = float(j) / (CollisionInterpolationData.InterpolationNum + 1);

				FVector Interpol_StartLoc = FMath::Lerp(Interpol_PrevStartLoc, Interpol_CurStartLoc, tmpAlpha);
				FVector Interpol_EndLoc = FMath::Lerp(Interpol_PrevEndLoc, Interpol_CurEndLoc, tmpAlpha);

				float Interpol_Radius = arr_PrevSocketLocDatas[i].Collision_Radius;
				float Interpol_HalfHeight = FVector::Distance(Interpol_StartLoc, Interpol_EndLoc) * 0.5f;

				FVector Interpol_CapsuleDir = (Interpol_EndLoc - Interpol_StartLoc).GetSafeNormal();
				FQuat Interpol_Rotation = FRotationMatrix::MakeFromZ(Interpol_CapsuleDir).ToQuat();

				FCollisionShape Interpol_CollisionShape = FCollisionShape::MakeCapsule(Interpol_Radius, Interpol_HalfHeight);

				TArray<FHitResult> Interpol_HitResult;
				bool Interpol_bHit = World->SweepMultiByChannel(
					Interpol_HitResult,
					Interpol_StartLoc,
					Interpol_EndLoc,
					Interpol_Rotation,
					CollisionChannel,
					Interpol_CollisionShape,
					tmpParam
				);

				if (Interpol_HitResult.IsValidIndex(0))
				{
					for (int h = 0; h < Interpol_HitResult.Num(); h++)
					{
						APlayerCharacter* Interpol_tmpActor = Cast<APlayerCharacter>(Interpol_HitResult[h].GetActor());
						if (IsValid(Interpol_tmpActor))
						{
							bool Interpol_IsAlreadyHit = arr_HittedActorInfo.ContainsByPredicate(
								[Interpol_tmpActor](const FSTR_ANSMeleeAttackHittedActorInfo& _Info)
								{
									return _Info.HittedActor == Interpol_tmpActor;
								}
							);

							if (Interpol_IsAlreadyHit == false)
							{
								FSTR_ANSMeleeAttackHittedActorInfo Interpol_NewInfo;
								Interpol_NewInfo.HittedActor = Interpol_tmpActor;
								Interpol_NewInfo.TimeAfterHit = 0.0f;

								arr_HittedActorInfo.Add(Interpol_NewInfo);
							}
						}
					}
				}

				// 디버그 그리기
				if (DrawDebugInfo.IsDrawDebug == true)
				{
					if (Interpol_bHit == true)
					{
						DrawDebugCapsule(
							World,
							(Interpol_StartLoc + Interpol_EndLoc) * 0.5f,
							Interpol_HalfHeight,
							Interpol_Radius,
							Interpol_Rotation,
							FColor::Green,
							false,
							DrawDebugInfo.DrawDebugTime
						);
					}
					else
					{
						DrawDebugCapsule(
							World,
							(Interpol_StartLoc + Interpol_EndLoc) * 0.5f,
							Interpol_HalfHeight,
							Interpol_Radius,
							Interpol_Rotation,
							FColor::Red,
							false,
							DrawDebugInfo.DrawDebugTime
						);
					}
				}
			}
		}
	}

	// 피격 판정 수행
	for (int i = 0; i < arr_SocketLocDatas.Num(); i++)
	{
		tmpInfo = arr_SocketLocDatas[i];

		tmpStartLoc = tmpInfo.SocketLoc_Start;
		tmpEndLoc = tmpInfo.SocketLoc_End;
		tmpRadius = tmpInfo.Collision_Radius;
		tmpHalfHeight = FVector::Distance(tmpStartLoc, tmpEndLoc) * 0.5f;
		tmpShape = FCollisionShape::MakeCapsule(tmpRadius, tmpHalfHeight);
		tmpCapsuleDir = (tmpEndLoc - tmpStartLoc).GetSafeNormal();
		FQuat tmpRotation = FRotationMatrix::MakeFromZ(tmpCapsuleDir).ToQuat();

		TArray<FHitResult> HitResult;
		bool bHit = World->SweepMultiByChannel(
			HitResult,
			tmpStartLoc,
			tmpEndLoc,
			tmpRotation,
			CollisionChannel,
			tmpShape,
			tmpParam
		);

		// 피격 당한 모든 액터 저장하기
		if (HitResult.IsValidIndex(0) == true)
		{
			for (int j = 0; j < HitResult.Num(); j++)
			{
				AActor* tmpActor = HitResult[j].GetActor();
				if (IsValid(tmpActor))
				{
					bool IsAlreadyHit = arr_HittedActorInfo.ContainsByPredicate(
						[tmpActor](const FSTR_ANSMeleeAttackHittedActorInfo& _Info)
						{
							return _Info.HittedActor == tmpActor;
						}
					);

					if (IsAlreadyHit == false)
					{
						FSTR_ANSMeleeAttackHittedActorInfo NewInfo;
						NewInfo.HittedActor = tmpActor;
						NewInfo.TimeAfterHit = 0.0f;

						arr_HittedActorInfo.Add(NewInfo);
					}
				}
			}
		}

		// 디버그 그리기
		if (DrawDebugInfo.IsDrawDebug == true)
		{
			if (bHit == true)
			{
				DrawDebugCapsule(
					World,
					(tmpStartLoc + tmpEndLoc) * 0.5f,
					tmpHalfHeight,
					tmpRadius,
					tmpRotation,
					FColor::Green,
					false,
					DrawDebugInfo.DrawDebugTime
				);
			}
			else
			{
				DrawDebugCapsule(
					World,
					(tmpStartLoc + tmpEndLoc) * 0.5f,
					tmpHalfHeight,
					tmpRadius,
					tmpRotation,
					FColor::Red,
					false,
					DrawDebugInfo.DrawDebugTime
				);
			}
		}
	}

	// 플레이어에게 대미지 입히기
	for (int i = 0; i < arr_HittedActorInfo.Num(); i++)
	{
		APlayerCharacter* tmpPlayer = Cast<APlayerCharacter>(arr_HittedActorInfo[i].HittedActor);

		if (IsValid(tmpPlayer) && arr_HittedActorInfo[i].TimeAfterHit <= 0.0f)
		{
			if (tmpPlayer->GetCurHP() > 0.0f)
			{
				float tmpDamage = OwnerDamage * DamageMultiply;
				FVector tmpUpVector = tmpPlayer->GetActorUpVector();
				FVector tmpRightVector = tmpPlayer->GetActorRightVector();

				tmpPlayer->CalculateCurHPWithDamage(-tmpDamage, Owner->GetActorLocation(), tmpUpVector, tmpRightVector);
			}
		}
	}

	arr_PrevSocketLocDatas = arr_SocketLocDatas;
}

void UANS_EnemyCharacterMeleeAttack::NotifyEnd(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation)
{
}
