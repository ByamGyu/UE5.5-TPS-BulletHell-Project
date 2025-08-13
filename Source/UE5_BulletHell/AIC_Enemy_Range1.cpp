#include "AIC_Enemy_Range1.h"
#include "Enemy_Range1.h"
#include "BehaviorTree/BehaviorTree.h"
#include "BehaviorTree/BlackboardData.h"
#include "BehaviorTree/BlackboardComponent.h"



AAIC_Enemy_Range1::AAIC_Enemy_Range1()
{
	static ConstructorHelpers::FObjectFinder<UBehaviorTree> BTAsset(TEXT("/Game/MyFolder/EnemyCharacters/Range1/BT_Enemy_Range1"));
	if (BTAsset.Succeeded()) BT = BTAsset.Object;

	static ConstructorHelpers::FObjectFinder<UBlackboardData> BBAsset(TEXT("/Game/MyFolder/EnemyCharacters/Range1/BB_Enemy_Range1"));
	if (BBAsset.Succeeded()) BB = BBAsset.Object;
}

void AAIC_Enemy_Range1::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);


	UBlackboardComponent* BlackboardComp = Blackboard; // UE5 오면서 바뀜
	if (UseBlackboard(BB, BlackboardComp)) // UE5 오면서 바뀜
	{
		//BlackboardComp->SetValueAsVector(HomePosKey, InPawn->GetActorLocation());
		BlackboardComp->SetValueAsVector(FName("SpawnLoc"), InPawn->GetActorLocation());

		if (!RunBehaviorTree(BT))
		{
			if (GEngine != nullptr) GEngine->AddOnScreenDebugMessage(-1, 1, FColor::Red, TEXT("AIC_Enemy_Range1::OnPossess: Can't run BT!"));
		}
	}
}
