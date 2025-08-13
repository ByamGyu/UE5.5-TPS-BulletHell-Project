#pragma once

#include "CoreMinimal.h"
#include "AllMonsterBase.h"
#include "Enemy_Boss_Final.generated.h"

class AMyPlayerController;



UCLASS()
class UE5_BULLETHELL_API AEnemy_Boss_Final : public AAllMonsterBase
{
	GENERATED_BODY()
	

public:
	AEnemy_Boss_Final();


protected:
	virtual void BeginPlay();
	virtual void Tick(float DeltaTime) override;

	void Dead(const FVector _AttackerLocation, bool _IsRandomPlayDeathAnim) override;
	void PlayDeathAnimation(const FVector _AttackerLocation = FVector(-1.0f, -1.0f, -1.0f), bool _IsRandomPlayDeathAnim = false) override;

	void CalculateCurHPWithDamage(const int _Damage, const FVector _AttackerLoc, const FVector _AttackerUpVector, const FVector _AttackerRightVector) override;

	void SetActive(const bool _Value) override;


private:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = CharacterInfo, meta = (AllowPrivateAccess = "true"))
	int BossPatternInfo_CurPhase;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = CharacterInfo, meta = (AllowPrivateAccess = "true"))
	int BossPatternInfo_MaxPhase;

	UPROPERTY()
	FTimerHandle TimerHandle_RunDestroyActor;
	UPROPERTY()
	float DestroyActorAfterTime = 5.0f;

	UPROPERTY()
	FTimerHandle TimerHandle_ChangePhaseRecoverAllHP;
	UPROPERTY()
	float ChangePhaseRecoverAllHPTime = 1.45f;


	UPROPERTY()
	AMyPlayerController* TargetPlayerController;


public:
	void BossPatternChangePhase(int _Value);


private:
	AMyPlayerController* GetTargetPlayerController();

	void TimerHandleFunc_RunDestroyActor();
	void DestroyActor();

	void TimerHandleFunc_RunChangePhaseRecoverAllHP();
	void ChangePhaseRecoverAllHP();
};
