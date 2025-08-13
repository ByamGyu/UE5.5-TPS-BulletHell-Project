#include "EffectManagerSubsystem.h"
#include "Kismet/GameplayStatics.h"
#include "NiagaraFunctionLibrary.h"



UEffectManagerSubsystem::UEffectManagerSubsystem()
{
	
}

void UEffectManagerSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);


	Arr_NSEffects.Empty();
	Arr_PSEffects.Empty();

	if (GetWorld() != nullptr) CurWorld = GetWorld();

	InitEffects();
}

void UEffectManagerSubsystem::Deinitialize()
{
	Super::Deinitialize();
}

void UEffectManagerSubsystem::InitEffects()
{
	// 나이아가라 복사1
	//UNiagaraSystem* NS_BulletHit1 = LoadObject<UNiagaraSystem>(nullptr, TEXT(""));
	//if (NS_BulletHit1 != nullptr) Arr_NiagaraSystemEffects.Add(TEXT(""), NS_BulletHit1);

	// 캐스케이드 복사2
	//UParticleSystem* PS_BulletHit1 = LoadObject<UParticleSystem>(nullptr, TEXT(""));
	//if (PS_BulletHit1 != nullptr) Arr_PSEffects.Add(TEXT(""), PS_BulletHit1);


	//// 나이아가라 이펙트들
	UNiagaraSystem* NS_BulletHit1 = LoadObject<UNiagaraSystem>(nullptr, TEXT(""));
	if (NS_BulletHit1 != nullptr) Arr_NSEffects.Add(TEXT(""), NS_BulletHit1);

			
	// Enemy_Turret1 탄환 착탄 이펙트
	UParticleSystem* PS_EnemyTurret1_BulletHit = LoadObject<UParticleSystem>(nullptr, TEXT("/Game/ParagonProps/FX/Particles/Turret/P_SentryTurret_Beam_CharacterImpact"));
	if (PS_EnemyTurret1_BulletHit != nullptr) Arr_PSEffects.Add(TEXT("Enemy_Turret1_Bullet_Impact"), PS_EnemyTurret1_BulletHit);

	// Enemy_Range1 탄환 착탄 이펙트
	UParticleSystem* PS_EnemyRange1_BulletHit = LoadObject<UParticleSystem>(nullptr, TEXT("/Game/ParagonMinions/FX/Particles/PlayerBuffs/P_CarriedBuff_Mid_BlueBuff_End"));
	if (PS_EnemyRange1_BulletHit != nullptr) Arr_PSEffects.Add(TEXT("Enemy_Range1_Bullet_Impact"), PS_EnemyRange1_BulletHit);
	// Enemy_Range1 탄환 착탄 연기 이펙트
	UParticleSystem* PS_EnemyRange1_BulletHit_Smoke = LoadObject<UParticleSystem>(nullptr, TEXT("/Game/ParagonMinions/FX/Particles/PlayerBuffs/P_CarriedBuff_Received_Mid_Blue"));
	if (PS_EnemyRange1_BulletHit_Smoke != nullptr) Arr_PSEffects.Add(TEXT("Enemy_Range1_Bullet_Impact_Smoke"), PS_EnemyRange1_BulletHit_Smoke);

	// Enemy_Siege1 탄환 착탄 이펙트
	UParticleSystem* PS_EnemySiege1_BulletHit = LoadObject<UParticleSystem>(nullptr, TEXT("/Game/ParagonMinions/FX/Particles/PlayerBuffs/P_CarriedBuff_GoldBuff_End"));
	if (PS_EnemySiege1_BulletHit != nullptr) Arr_PSEffects.Add(TEXT("Enemy_Siege1_Bullet_Impact"), PS_EnemySiege1_BulletHit);

	// 플레이어 캐릭터 라이플 총구 이펙트
	UParticleSystem* PS_PlayerCharacter_MuzzleFlash_Rifle = LoadObject<UParticleSystem>(nullptr, TEXT("/Game/ParagonWraith/FX/Particles/Abilities/Primary/FX/P_Wraith_Primary_MuzzleFlash_Rifle"));
	if (PS_PlayerCharacter_MuzzleFlash_Rifle != nullptr) Arr_PSEffects.Add(TEXT("PlayerCharacter_MuzzleFlash_Rifle"), PS_PlayerCharacter_MuzzleFlash_Rifle);
	// 플레이어 캐릭터 라이플 착탄(월드) 이펙트
	UParticleSystem* PS_PlayerCharacter_Bullet_OnHit_World = LoadObject<UParticleSystem>(nullptr, TEXT("/Game/ParagonWraith/FX/Particles/Abilities/Primary/FX/P_Wraith_Primary_HitCharacter"));
	if (PS_PlayerCharacter_Bullet_OnHit_World != nullptr) Arr_PSEffects.Add(TEXT("PlayerCharacter_Rifle_Bullet_Hit_World"), PS_PlayerCharacter_Bullet_OnHit_World);

	// 플레이어 캐릭터 샷건 총구 이펙트
	UParticleSystem* PS_PlayerCharacter_MuzzleFlash_Shotgun = LoadObject<UParticleSystem>(nullptr, TEXT("/Game/ParagonWraith/FX/Particles/Abilities/Primary/FX/P_Wraith_Primary_MuzzleFlash_ShotGun"));
	if (PS_PlayerCharacter_MuzzleFlash_Shotgun != nullptr) Arr_PSEffects.Add(TEXT("PlayerCharacter_MuzzleFlash_Shotgun"), PS_PlayerCharacter_MuzzleFlash_Shotgun);
	// 플레이어 캐릭터 샷건 착탄(월드) 이펙트
	UParticleSystem* PS_PlayerCharacter_Shotgun_Bullet_OnHit_World = LoadObject<UParticleSystem>(nullptr, TEXT("/Game/ParagonWraith/FX/Particles/Abilities/Primary/FX/P_Wraith_Primary_HitCharacter"));
	if (PS_PlayerCharacter_Shotgun_Bullet_OnHit_World != nullptr) Arr_PSEffects.Add(TEXT("PlayerCharacter_Shotgun_Bullet_Hit_World"), PS_PlayerCharacter_Shotgun_Bullet_OnHit_World);

	// 점수 아이템 액터 사라질 때
	UParticleSystem* PS_ScoreActor_Disappear = LoadObject<UParticleSystem>(nullptr, TEXT("/Game/ParagonMinions/FX/Particles/PlayerBuffs/P_CarriedBuff_Received_Green"));
	if (PS_ScoreActor_Disappear != nullptr) Arr_PSEffects.Add(TEXT("ScoreActor_Disappear"), PS_ScoreActor_Disappear);
	// 플레이어가 점수 아이템 액터로 점수 얻을 때
	UParticleSystem* PS_PlayerCharacter_AddScore = LoadObject<UParticleSystem>(nullptr, TEXT("/Game/ParagonMinions/FX/Particles/SharedGameplay/States/Mana/P_ManaGain"));
	if (PS_PlayerCharacter_AddScore != nullptr) Arr_PSEffects.Add(TEXT("PlayerCharacter_AddScore"), PS_PlayerCharacter_AddScore);
}

void UEffectManagerSubsystem::SpawnEffectAtLocation(const FString& _EffectName, FVector _Location, FRotator _Rotation, FVector _Scale)
{
	if (GetWorld() != nullptr) CurWorld = GetWorld();


	UNiagaraSystem* tmpNiagaraSystem = Arr_NSEffects.FindRef(_EffectName);
	if (tmpNiagaraSystem != nullptr)
	{
		UNiagaraFunctionLibrary::SpawnSystemAtLocation(
			CurWorld,
			tmpNiagaraSystem,
			_Location,
			_Rotation,
			_Scale,
			true,
			true,
			ENCPoolMethod::AutoRelease
		);

		return;
	}

	UParticleSystem* tmpCascadeEffect = Arr_PSEffects.FindRef(_EffectName);
	if(tmpCascadeEffect != nullptr)
	{
		UGameplayStatics::SpawnEmitterAtLocation(
			CurWorld,
			tmpCascadeEffect,
			FTransform(_Rotation, _Location, _Scale),
			true
		);

		return;
	}

	if (GEngine != nullptr) GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Red, FString::Printf(TEXT("EffectManagerSubsystem::SpawnEffectAtLocation: EffectName: %s is Not Exist!"), *_EffectName));
}

void UEffectManagerSubsystem::SpawnEffectAttached(const FString& _EffectName, USceneComponent* _AttachToComponent, FName _SocketName, FVector _LocOffset, FRotator _Rotation, FVector _Scale)
{
	UNiagaraSystem* tmpNiagaraSystem = Arr_NSEffects.FindRef(_EffectName);
	if (tmpNiagaraSystem != nullptr)
	{
		UNiagaraFunctionLibrary::SpawnSystemAttached(
			tmpNiagaraSystem,
			_AttachToComponent,
			_SocketName,
			_LocOffset,
			_Rotation,
			EAttachLocation::SnapToTargetIncludingScale,
			true,
			true
		);

		return;
	}

	UParticleSystem* tmpCascadeEffect = Arr_PSEffects.FindRef(_EffectName);
	if (tmpCascadeEffect != nullptr)
	{
		UGameplayStatics::SpawnEmitterAttached(
			tmpCascadeEffect,
			_AttachToComponent,
			_SocketName,
			_LocOffset,
			_Rotation,
			_Scale
		);

		return;
	}

	if (GEngine != nullptr) GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Red, FString::Printf(TEXT("EffectManagerSubsystem::SpawnEffectAttached: EffectName: %s is Not Exist!"), *_EffectName));
}
