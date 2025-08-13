#include "BTS_DetectPlayerCharacter.h"

#include "define.h"
#include "DrawDebugHelpers.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "Engine/OverlapResult.h"

#include "PlayerCharacter.h"
#include "AllMonsterBase.h"
#include "AIC_Base.h"

// 개별 설정이 존재하는 클래스
#include "Enemy_Turret1.h"
#include "Enemy_Melee1.h"



UBTS_DetectPlayerCharacter::UBTS_DetectPlayerCharacter()
{
	NodeName = TEXT("BTS_DetectPlayer");
	Interval = 0.2f;
	RandomDeviation = 0.0f;

	DetectRadius = 0.0f;
	TargetOffRadius = 4000.0f;
	ViewSocketName = FName("head");

	DrawDebugInfo.DrawDebugTime = 0.15f;
	DrawDebugInfo.IsDrawDebug = false;

	ViewAngle = 0.0f;
}

void UBTS_DetectPlayerCharacter::TickNode(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds)
{
	Super::TickNode(OwnerComp, NodeMemory, DeltaSeconds);


	// 사용하는 캐릭터 가져오기
	ACharacter* Owner = Cast<ACharacter>(OwnerComp.GetAIOwner()->GetPawn());
	if (Owner == nullptr)
	{
		if(GEngine != nullptr) GEngine->AddOnScreenDebugMessage(-1, 1, FColor::Red, TEXT("BTS_DetectPlayerCharacter::TickNode(): Owner is nullptr"));
		return;
	}

	// World 확인
	if (World == nullptr)
	{
		World = Owner->GetWorld();
		if (World == nullptr)
		{
			if (GEngine != nullptr) GEngine->AddOnScreenDebugMessage(-1, 1, FColor::Red, TEXT("BTS_DetectPlayerCharacter::TickNode(): World is nullptr"));
			return;
		}
	}

	// BB의 Target 변수에 값이 있으면
	if (OwnerComp.GetBlackboardComponent()->GetValueAsObject("Target") != nullptr)
	{
		AActor* tmpTarget = Cast<AActor>(OwnerComp.GetBlackboardComponent()->GetValueAsObject("Target"));
		if (tmpTarget != nullptr)
		{
			float tmpDistnaceTo = Owner->GetDistanceTo(tmpTarget);

			// 터렛인 경우 조준 수정
			if (Cast<AEnemy_Turret1>(Owner) != nullptr)
			{
				Cast<AEnemy_Turret1>(Owner)->SetAiming(true);
			}

			// TargetOffRadius 보다 길면 BB의 Target값 초기화
			if (tmpDistnaceTo > TargetOffRadius)
			{
				// BB값 수정
				OwnerComp.GetBlackboardComponent()->SetValueAsObject(AAIC_Base::TargetKey, nullptr);
				// 클래스 변수 값 수정
				Cast<AAllMonsterBase>(Owner)->SetTarget(nullptr);
			}
		}

		if (IsUseForgetPlayerWhenPlayerDisappearFromSight == false)
		{
			return;
		}
	}
	else
	{
		// 터렛일 경우 조준 수정함
		if (Cast<AEnemy_Turret1>(Owner) != nullptr)
		{
			Cast<AEnemy_Turret1>(Owner)->SetAiming(false);
		}
	}

	// 캐릭터 클래스가 Enemy_Melee1이 아니면
	if (Cast<AEnemy_Melee1>(Owner) == nullptr)
	{
		// 탐지 중심부
		//FVector Center = Owner->GetActorLocation();
		FVector Center;

		if (Owner->GetMesh()->DoesSocketExist(ViewSocketName) == true)
		{
			//if (GEngine != nullptr) GEngine->AddOnScreenDebugMessage(-1, 1, FColor::Red, TEXT("BTS_DetectPlayerCharacter::TickNode(): Socket is Exist"));
			Center = Owner->GetMesh()->GetSocketLocation(ViewSocketName);
		}
		else
		{
			if (Owner->GetMesh()->DoesSocketExist(FName("head")))
			{
				//if (GEngine != nullptr) GEngine->AddOnScreenDebugMessage(-1, 1, FColor::Red, TEXT("BTS_DetectPlayerCharacter::TickNode(): head Socket is Exist"));
				Center = Owner->GetMesh()->GetSocketLocation(FName("head"));
			}
			else
			{
				//if (GEngine != nullptr) GEngine->AddOnScreenDebugMessage(-1, 1, FColor::Red, TEXT("BTS_DetectPlayerCharacter::TickNode(): Socket is Not Exist"));
				Center = Owner->GetActorLocation();
			}
		}


		TArray<FOverlapResult> OverlapResults;
		// 제외사항(AI가 조종하는 캐릭터 본인)
		FCollisionQueryParams CollisionQueryParam(NAME_None, false, Owner);
		bool bResult = World->OverlapMultiByChannel
		(
			OverlapResults,
			Center,
			FQuat::Identity,
			ECollisionChannel::ECC_GameTraceChannel14, // 플레이어 캐릭터 감지
			FCollisionShape::MakeSphere(DetectRadius),
			CollisionQueryParam
		);

		// 감지된 것이 있는지
		if (bResult == true)
		{
			if (GEngine != nullptr && DrawDebugInfo.IsDrawDebug == true) GEngine->AddOnScreenDebugMessage(-1, 1, FColor::Red, TEXT("BTS_DetectPlayerCharacter::TickNode(): Detect Something, Num: " + FString::FromInt(OverlapResults.Num())));

			if (DrawDebugInfo.IsDrawDebug == true)
			{
				DrawDebugSphere(
					World,
					Center,
					DetectRadius,
					18,
					FColor::Red,
					false,
					DrawDebugInfo.DrawDebugTime
				);
			}

			for (int i = 0; i < OverlapResults.Num(); i++)
			{
				APlayerCharacter* tmpPlayerCharacter = Cast<APlayerCharacter>(OverlapResults[i].GetActor());
				// 감지된 캐릭터가 플레이어 클래스고, 플레이어가 조종하고 있다면
				if (tmpPlayerCharacter != nullptr && tmpPlayerCharacter->GetController()->IsPlayerController() == true)
				{
					FVector OwnerForward = OwnerComp.GetAIOwner()->GetPawn()->GetActorForwardVector();
					OwnerForward.Z = 0.0f;
					OwnerForward.Normalize();
					FVector TargetDir = (tmpPlayerCharacter->GetActorLocation() - OwnerComp.GetAIOwner()->GetPawn()->GetActorLocation()).GetSafeNormal();
					TargetDir.Z = 0.0f; // 높낮이 제외
					TargetDir.Normalize();

					// Owner와 탐지된 대상 사이에 벽이 있는지 확인하기
					FVector LT_StartLoc = Owner->GetMesh()->GetSocketLocation(FName(ViewSocketName));
					FVector LT_TargetLoc = tmpPlayerCharacter->GetActorLocation();
					FVector LT_TargetDir = (LT_TargetLoc - LT_StartLoc).GetSafeNormal();

					// 벽이 있는지 없는지 라인트레이스 실행
					FHitResult HitResult;
					FCollisionQueryParams CollisionParams; // 제외 대상
					CollisionParams.AddIgnoredActor(Owner);

					bool bHit = World->LineTraceSingleByChannel
					(
						HitResult,
						LT_StartLoc,
						LT_TargetLoc,
						ECollisionChannel::ECC_GameTraceChannel15, // Detect World Static
						CollisionParams
					);

					if (bHit == true) // 벽이 있다!
					{
						if (HitResult.GetActor() != nullptr) // 진짜로 있다!
						{
							if(GEngine != nullptr && DrawDebugInfo.IsDrawDebug == true) GEngine->AddOnScreenDebugMessage(-1, 1, FColor::Red, TEXT("BTS_DetectPlayerCharacter::TickNode(): Detect Wall"));

							if (DrawDebugInfo.IsDrawDebug == true)
							{
								DrawDebugLine(World, HitResult.TraceStart, HitResult.ImpactPoint, FColor::Red, false, DrawDebugInfo.DrawDebugTime);
								DrawDebugSolidBox(GetWorld(), HitResult.ImpactPoint, FVector(7.5f), FColor::Red, false, DrawDebugInfo.DrawDebugTime);
							}							

							// BB의 Target 값 제거
							OwnerComp.GetBlackboardComponent()->SetValueAsObject(AAIC_Base::TargetKey, nullptr);
							// Owner의 Target 값 제거
							Cast<AAllMonsterBase>(Owner)->SetTarget(nullptr);

							// 터렛일 경우 조준 수정함
							if (Cast<AEnemy_Turret1>(Owner) != nullptr)
							{
								Cast<AEnemy_Turret1>(Owner)->SetAiming(false);
							}
							return;
						}
					}


					// 시야각 관련
					float Dot = FVector::DotProduct(OwnerForward, TargetDir);
					Dot = FMath::Clamp(Dot, -1.0f, 1.0f); // 안전성
					// 각도 알아보기 편하게 바꾸기
					float AcosAngle = FMath::Acos(Dot);
					float AngleDegree = FMath::RadiansToDegrees(AcosAngle);
					if (GEngine != nullptr && DrawDebugInfo.IsDrawDebug == true) GEngine->AddOnScreenDebugMessage(-1, 1, FColor::Red, FString("BTS_DetectPlayerCharacter::TickNode(): AngleDegree: ") + FString::SanitizeFloat(AngleDegree));

					// 시야각(ViewingAngle)에 있으면 감지 (ViewingAngle이 0이면 360도 감지임)
					if (AngleDegree <= (ViewAngle * 0.5f))
					{
						if (GEngine != nullptr && DrawDebugInfo.IsDrawDebug == true)
						{
							GEngine->AddOnScreenDebugMessage(-1, DeltaSeconds, FColor::Cyan, TEXT("BTS_DetectPlayerCharacter::TickNode: AngleDegree: ") + FString::SanitizeFloat(AngleDegree) + TEXT(", ViewAngle: ") + FString::SanitizeFloat(ViewAngle));
						}

						OwnerComp.GetBlackboardComponent()->SetValueAsObject(AAIC_Base::TargetKey, tmpPlayerCharacter);
						

						if (DrawDebugInfo.IsDrawDebug)
						{
							DrawDebugSphere(World, Center, DetectRadius, 18, FColor::Red, false, DrawDebugInfo.DrawDebugTime);
							DrawDebugPoint(World, tmpPlayerCharacter->GetActorLocation(), 50.0f, FColor::Red, false, DrawDebugInfo.DrawDebugTime);
							DrawDebugLine(World, LT_StartLoc, tmpPlayerCharacter->GetActorLocation(), FColor::Red, false, DrawDebugInfo.DrawDebugTime);
						}
						

						// EnemyCharacterBaseAll 클래스의 Target 변수에 값 입력
						Cast<AAllMonsterBase>(Owner)->SetTarget(tmpPlayerCharacter);

						if (GEngine != nullptr && DrawDebugInfo.IsDrawDebug == true) GEngine->AddOnScreenDebugMessage(-1, 1, FColor::Red, TEXT("BTS_DetectPlayerCharacter::TickNode(): Target Set"));

						// 터렛일 경우 조준 수정함
						if (Cast<AEnemy_Turret1>(Owner) != nullptr)
						{
							Cast<AEnemy_Turret1>(Owner)->SetAiming(true);
						}
					}
					// 시야각 밖에 있으면 (목표물 계속 유지해야해서 비활성화 함)
					else
					{
						//// BB의 Target 값 제거
						//OwnerComp.GetBlackboardComponent()->SetValueAsObject(AAIC_Base::TargetKey, nullptr);
						//// Owner의 Target 값 제거
						//Cast<AAllMonsterBase>(Owner)->SetTarget(nullptr);

						//// 터렛일 경우 조준 수정함
						//if (Cast<AEnemy_Turret1>(Owner) != nullptr)
						//{
						//	Cast<AEnemy_Turret1>(Owner)->SetAiming(false);
						//}
					}
				}
			}
		}
		else // 광역 탐지로 감지된게 없으면
		{
			if (GEngine != nullptr && DrawDebugInfo.IsDrawDebug == true) GEngine->AddOnScreenDebugMessage(-1, 1, FColor::Red, TEXT("BTS_DetectPlayerCharacter::TickNode(): Detect Fail"));

			if (DrawDebugInfo.IsDrawDebug == true)
			{
				DrawDebugSphere(
					World,
					Center,
					DetectRadius,
					18,
					FColor::Green,
					false,
					DrawDebugInfo.DrawDebugTime
				);
			}
		}
	}
	else // 캐릭터 클래스가 Enemy_Melee1이면
	{
		// 탐지 중심부
		FVector Center;
		if (Owner->GetMesh()->DoesSocketExist(ViewSocketName))
		{
			//if (GEngine != nullptr) GEngine->AddOnScreenDebugMessage(-1, 1, FColor::Red, TEXT("BTS_DetectPlayerCharacter::TickNode(): Melee Character Socket is Exist"));
			Center = Owner->GetMesh()->GetSocketLocation(ViewSocketName);
		}
		else
		{
			if (Owner->GetMesh()->DoesSocketExist("head"))
			{
				//if (GEngine != nullptr) GEngine->AddOnScreenDebugMessage(-1, 1, FColor::Red, TEXT("BTS_DetectPlayerCharacter::TickNode(): Melee Character head Socket is Exist"));
				Center = Owner->GetMesh()->GetSocketLocation("head");
			}
			else
			{
				//if (GEngine != nullptr) GEngine->AddOnScreenDebugMessage(-1, 1, FColor::Red, TEXT("BTS_DetectPlayerCharacter::TickNode(): Melee Character Socket is Not Exist"));
				Center = Owner->GetActorLocation();
			}
		}

		TArray<FOverlapResult> OverlapResults;
		// 제외사항(AI가 조종하는 캐릭터 본인)
		FCollisionQueryParams CollisionQueryParam(NAME_None, false, Owner);
		bool bResult = World->OverlapMultiByChannel
		(
			OverlapResults,
			Center,
			FQuat::Identity,
			ECollisionChannel::ECC_GameTraceChannel14, // DetectPlayerCharacter
			FCollisionShape::MakeSphere(DetectRadius),
			CollisionQueryParam
		);

		if (bResult == true)
		{
			if (DrawDebugInfo.IsDrawDebug == true)
			{
				DrawDebugSphere(
					World,
					Center,
					DetectRadius,
					18,
					FColor::Red,
					false,
					DrawDebugInfo.DrawDebugTime
				);
			}

			for (int i = 0; i < OverlapResults.Num(); i++)
			{
				AActor* tmpCharacter = OverlapResults[i].GetActor();
				// 플레이어를 감지한게 맞으면 Target값 설정하고 break;
				if (Cast<APlayerCharacter>(tmpCharacter) != nullptr)
				{
					OwnerComp.GetBlackboardComponent()->SetValueAsObject(AAIC_Base::TargetKey, tmpCharacter);

					if (DrawDebugInfo.IsDrawDebug == true)
					{
						DrawDebugLine(World, Center, tmpCharacter->GetActorLocation(), FColor::Red, false, DrawDebugInfo.DrawDebugTime);
					}					

					break;
				}
			}
		}
		else
		{
			if (DrawDebugInfo.IsDrawDebug == true)
			{
				DrawDebugSphere(
					World,
					Center,
					DetectRadius,
					18,
					FColor::Green,
					false,
					DrawDebugInfo.DrawDebugTime
				);

				//DrawDebugLine(World, Center.TraceStart, bResult.ImpactPoint, FColor::Red, false, DrawDebugInfo.DrawDebugTime);
				//DrawDebugSolidBox(GetWorld(), HitResult.ImpactPoint, FVector(7.5f), FColor::Red, false, DrawDebugInfo.DrawDebugTime);
			}
		}
	}
}
