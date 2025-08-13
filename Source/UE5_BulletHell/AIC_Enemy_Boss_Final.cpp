#include "AIC_Enemy_Boss_Final.h"
#include "Enemy_Boss_Final.h"
#include "BehaviorTree/BehaviorTree.h"
#include "BehaviorTree/BlackboardData.h"
#include "BehaviorTree/BlackboardComponent.h"



AAIC_Enemy_Boss_Final::AAIC_Enemy_Boss_Final()
{
	static ConstructorHelpers::FObjectFinder<UBehaviorTree> BTAsset(TEXT("/Game/MyFolder/EnemyCharacters/Boss_Final/BT_Boss_Final"));
	if (BTAsset.Succeeded()) BT = BTAsset.Object;

	static ConstructorHelpers::FObjectFinder<UBlackboardData> BBAsset(TEXT("/Game/MyFolder/EnemyCharacters/Boss_Final/BB_Boss_Final"));
	if (BBAsset.Succeeded()) BB = BBAsset.Object;
}

void AAIC_Enemy_Boss_Final::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);


	UBlackboardComponent* BlackboardComp = Blackboard; // UE5 오면서 바뀜
	if (UseBlackboard(BB, BlackboardComp)) // UE5 오면서 바뀜
	{
		//BlackboardComp->SetValueAsVector(HomePosKey, InPawn->GetActorLocation());
		BlackboardComp->SetValueAsVector(FName("SpawnLoc"), InPawn->GetActorLocation());

		if (!RunBehaviorTree(BT))
		{
			//if (GEngine != nullptr) GEngine->AddOnScreenDebugMessage(-1, 1, FColor::Red, TEXT("AIC_Enemy_Boss_Final::OnPossess: Can't run BT!"));
		}
	}
}
