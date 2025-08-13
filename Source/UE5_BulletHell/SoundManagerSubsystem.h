#pragma once

#include "EngineMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "SoundManagerSubsystem.generated.h"



UCLASS()
class UE5_BULLETHELL_API USoundManagerSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()
	


public:
	USoundManagerSubsystem();

	virtual bool ShouldCreateSubsystem(UObject* Outer) const { return true; }
	virtual void Initialize(FSubsystemCollectionBase& Collection) override; // 생성자 이후 실행
	virtual void Deinitialize() override; // 소멸자 같은거


private:
	UPROPERTY()
	UWorld* CurWorld;

	UPROPERTY(EditDefaultsOnly, Category = Sounds)
	TMap<FString, USoundBase*> Arr_SEs;
	UPROPERTY(EditDefaultsOnly, Category = Sounds)
	TMap<FString, USoundBase*> Arr_BGMs;

	UPROPERTY(EditDefaultsOnly, Category = Sounds)
	UAudioComponent* BGMPlayer1; // BGMPlayer끼리 돌아가면서 사용 (페이드인 아웃 때문에)
	UPROPERTY(EditDefaultsOnly, Category = Sounds)
	UAudioComponent* BGMPlayer2;
	UPROPERTY(EditDefaultsOnly, Category = Sounds)
	TArray<UAudioComponent*> Arr_BGMPlayers;



	// 사운드 관련 함수
public:
	// 초기화
	void InitAll();
	void InitSE();
	void InitBGM();

	// 배경음악 조작하기
	UFUNCTION(BlueprintCallable)
	void PlayBGM(float _Volume = 1.0f, float _FadeInDuration = 1.0f);
	UFUNCTION(BlueprintCallable)
	void StopAllBGM(float _FadeOutDuration = 1.0f);
	UFUNCTION(BlueprintCallable)
	void SetBGM(FString _BGMName);
	UFUNCTION(BlueprintCallable)
	void SetBGMVolume(float _Volume = 1.0f);

	void CreateBGMComponents();


public:
	UFUNCTION(BlueprintCallable)
	void PlaySEAtLocation(FString _SoundEffectName, FVector _Location);
	// SceneComponent는 루트컴포넌트 넘겨줘도 됨.
	UFUNCTION(BlueprintCallable)
	void PlaySEAttached(FString _SoundEffectName, USceneComponent* _SceneComponent);
};