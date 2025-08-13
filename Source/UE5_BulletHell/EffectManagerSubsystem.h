#pragma once

#include "EngineMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "EffectManagerSubsystem.generated.h"



class UNiagaraSystem;
class UParticleSystem;



UCLASS()
class UE5_BULLETHELL_API UEffectManagerSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()
	


public:
	UEffectManagerSubsystem();

	virtual bool ShouldCreateSubsystem(UObject* Outer) const { return true; }
	virtual void Initialize(FSubsystemCollectionBase& Collection) override; // 생성자 이후 실행
	virtual void Deinitialize() override; // 소멸자 같은거


private:
	UPROPERTY()
	UWorld* CurWorld;

	UPROPERTY(EditAnywhere)
	TMap<FString, TObjectPtr<UNiagaraSystem>> Arr_NSEffects;
	UPROPERTY(EditAnywhere)
	TMap<FString, TObjectPtr<UParticleSystem>> Arr_PSEffects;


	// 이펙트 관련 함수
public:
	// 초기화
	void InitEffects();


	// 이펙트 스폰하기(나이아가라, 캐스케이드 모두 가능)
	void SpawnEffectAtLocation(const FString& _EffectName, FVector _Location, FRotator _Rotation = FRotator::ZeroRotator, FVector _Scale = FVector::OneVector);

	void SpawnEffectAttached(const FString& _EffectName, USceneComponent* _AttachToComponent, FName _SocketName, FVector _LocOffset, FRotator _Rotation, FVector _Scale);
};
