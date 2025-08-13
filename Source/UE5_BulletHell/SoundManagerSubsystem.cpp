#include "SoundManagerSubsystem.h"
#include "EffectManagerSubsystem.h"



USoundManagerSubsystem::USoundManagerSubsystem()
{
	
}

void USoundManagerSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);


	InitAll();
}

void USoundManagerSubsystem::Deinitialize()
{
	Super::Deinitialize();
}

void USoundManagerSubsystem::InitAll()
{
	if (GetWorld() != nullptr) CurWorld = GetWorld();

	Arr_SEs.Empty();
	Arr_BGMPlayers.Empty();

	InitSE();
	InitBGM();
}

void USoundManagerSubsystem::InitSE()
{
	// 배열에 넣을 때 사용할 임시 변수
	USoundBase* SB_tmp = nullptr;


	//// 효과음 음원 복사1
	//static ConstructorHelpers::FObjectFinder<USoundBase> SE_PlayerSwordSwing(TEXT("/Game/MyFolder/SoundEffects/Sword/PlayerSwordSwing_Cue"));
	//if (SE_PlayerSwordSwing.Succeeded()) SB_tmp = SE_PlayerSwordSwing.Object;
	//Arr_SEs.Add("SE_PlayerSwordSwing", SB_tmp);

	// 플레이어 캐릭터 라이플 발사 효과음 
	SB_tmp = LoadObject<USoundBase>(nullptr, TEXT("/Game/MyFolder/SoundEffects/Futuristics_Weapons_Vol1/WAV/AssaultRifle_SingleShot_Cue"));
	if (SB_tmp != nullptr) Arr_SEs.Add("SE_PlayerCharacter_Rifle_Fire", SB_tmp);
	// 플레이어 캐릭터 라이플 재장전 효과음
	SB_tmp = LoadObject<USoundBase>(nullptr, TEXT("/Game/MyFolder/SoundEffects/Futuristics_Weapons_Vol1/WAV/AssaultRifle_Reload_Cue"));
	if(SB_tmp != nullptr) Arr_SEs.Add("SE_PlayerCharacter_Rifle_Reload", SB_tmp);

	// 플레이어 캐릭터 샷건 발사 효과음
	SB_tmp = LoadObject<USoundBase>(nullptr, TEXT("/Game/MyFolder/SoundEffects/Futuristics_Weapons_Vol1/WAV/Shotgun_Single_Shot_Cue"));
	if (SB_tmp != nullptr) Arr_SEs.Add("SE_PlayerCharacter_Shotgun_Fire", SB_tmp);
	// 플레이어 캐릭터 샷건 재장전 효과음
	SB_tmp = LoadObject<USoundBase>(nullptr, TEXT("/Game/MyFolder/SoundEffects/Futuristics_Weapons_Vol1/WAV/Shotgun_Reload_Cue"));
	if (SB_tmp != nullptr) Arr_SEs.Add("SE_PlayerCharacter_Shotgun_Reload", SB_tmp);

	// 플레이어 캐릭터가 점수 얻을 때 효과음
	SB_tmp = LoadObject<USoundBase>(nullptr, TEXT("/Game/MyFolder/SoundEffects/EverythingBundleSFX/UISFX/UISFXWav/UI_Pop_Up_Button_Hover_04"));
	if (SB_tmp != nullptr) Arr_SEs.Add("SE_PlayerCharacter_AddScore", SB_tmp);
}

void USoundManagerSubsystem::InitBGM()
{
	if (CurWorld == nullptr)
	{
		CurWorld = GetWorld();
		if (CurWorld == nullptr) return;
	}

	//// 배열에 넣을 때 사용할 임시 변수
	USoundBase* BGM_tmp;


	// 메인 메뉴 BGM
	BGM_tmp = LoadObject<USoundBase>(nullptr, TEXT("/Game/Intersonic_Music_Bundle_200_Unique_Music/Futuristic_Game_Theme/Futuristic_Boss_Battles/Loop_Versions/Cues/The_Powerless_91_BPM_Loop_Cue"));
	if (BGM_tmp != nullptr) Arr_BGMs.Add("BGM_MainMenu", BGM_tmp);
	// 필드 BGM
	BGM_tmp = LoadObject<USoundBase>(nullptr, TEXT("/Game/Intersonic_Music_Bundle_200_Unique_Music/Futuristic_Game_Theme/Futuristic_Boss_Battles/Loop_Versions/Cues/The_Leech_82_BPM_Loop_Cue"));
	if (BGM_tmp != nullptr) Arr_BGMs.Add("BGM_Field", BGM_tmp);
	// 보스전 BGM
	BGM_tmp = LoadObject<USoundBase>(nullptr, TEXT("/Game/Intersonic_Music_Bundle_200_Unique_Music/Futuristic_Game_Theme/Futuristic_Boss_Battles/Loop_Versions/Cues/Artillery_130_BPM_Loop_Cue"));
	if (BGM_tmp != nullptr) Arr_BGMs.Add("BGM_Boss", BGM_tmp);
}

void USoundManagerSubsystem::PlayBGM(float _Volume, float _FadeInDuration)
{
	for (int i = 0; i < Arr_BGMPlayers.Num(); i++)
	{
		if (Arr_BGMPlayers[i]->IsPlaying() == false)
		{
			Arr_BGMPlayers[i]->SetVolumeMultiplier(1.0f);
			Arr_BGMPlayers[i]->FadeIn(_FadeInDuration, _Volume);

			break;
		}
	}
}

void USoundManagerSubsystem::StopAllBGM(float _FadeOutDuration)
{
	for (int i = 0; i < Arr_BGMPlayers.Num(); i++)
	{
		if (IsValid(Arr_BGMPlayers[i]) == true && Arr_BGMPlayers[i]->IsPlaying() == true)
		{
			Arr_BGMPlayers[i]->FadeOut(_FadeOutDuration, 0.0f);
		}
	}
}

void USoundManagerSubsystem::SetBGM(FString _BGMName)
{
	// 사운드 컴포넌트가 없을 수 있어서 필요한 과정임
	CreateBGMComponents();
	

	// 반복 설정은 사운드 큐 파일에서 설정하는거임
	USoundBase* tmpSound;
	bool IsExist = Arr_BGMs.Contains(_BGMName);
	if (IsExist == false)
	{
		return;
	}
	else
	{
		tmpSound = Arr_BGMs[_BGMName];
	}

	for (int i = 0; i < Arr_BGMPlayers.Num(); i++)
	{
		if (Arr_BGMPlayers[i]->IsPlaying() == false)
		{
			Arr_BGMPlayers[i]->SetSound(tmpSound);
			break;
		}
	}
}

void USoundManagerSubsystem::SetBGMVolume(float _Volume)
{
	// 사운드 컴포넌트가 없을 수 있어서 필요한 과정임
	CreateBGMComponents();

	for (int i = 0; i < Arr_BGMPlayers.Num(); i++)
	{
		Arr_BGMPlayers[i]->SetVolumeMultiplier(_Volume);
	}
}

void USoundManagerSubsystem::CreateBGMComponents()
{
	if (BGMPlayer1 == nullptr)
	{
		BGMPlayer1 = UGameplayStatics::SpawnSound2D
		(
			GetWorld(),
			Arr_BGMs["BGM_Field"],
			1.0f,
			1.0f,
			0.0f,
			nullptr,
			true,
			false
		);

		BGMPlayer1->Stop();
		Arr_BGMPlayers.Add(BGMPlayer1);
	}
	if (BGMPlayer2 == nullptr)
	{
		BGMPlayer2 = UGameplayStatics::SpawnSound2D
		(
			GetWorld(),
			Arr_BGMs["BGM_Field"],
			1.0f,
			1.0f,
			0.0f,
			nullptr,
			true,
			false
		);

		BGMPlayer2->Stop();
		Arr_BGMPlayers.Add(BGMPlayer2);
	}
}


void USoundManagerSubsystem::PlaySEAtLocation(FString _SoundEffectName, FVector _Location)
{
	if (CurWorld != nullptr)
	{
		CurWorld = GetWorld();
		if (CurWorld == nullptr)
		{
			if (GEngine != nullptr) GEngine->AddOnScreenDebugMessage(-1, 2, FColor::Red, TEXT("SoundManagerSubsystem::PlaySoundAtLocation(): CurWorld Is Not Exist!"));
			return;
		}
	}	

	bool IsExist = Arr_SEs.Contains(_SoundEffectName);
	if (IsExist == true)
	{
		UGameplayStatics::PlaySoundAtLocation(
			GetWorld(), 
			Arr_SEs[_SoundEffectName], 
			_Location, 
			1.0f, 
			1.0f, 
			0.0f
		);
	}
	else if (GEngine != nullptr) GEngine->AddOnScreenDebugMessage(-1, 2, FColor::Red, TEXT("SoundManagerSubsystem::PlaySoundAtLocation(): SE Not Exist!"));
}

void USoundManagerSubsystem::PlaySEAttached(FString _SoundEffectName, USceneComponent* _SceneComponent)
{
	if (CurWorld != nullptr)
	{
		CurWorld = GetWorld();
		if (CurWorld == nullptr)
		{
			if (GEngine != nullptr) GEngine->AddOnScreenDebugMessage(-1, 2, FColor::Red, TEXT("SoundManagerSubsystem::PlaySEAttached(): CurWorld Is Not Exist!"));
			return;
		}
	}

	bool IsExist = Arr_SEs.Contains(_SoundEffectName);
	if (IsExist == true)
	{
		UGameplayStatics::SpawnSoundAttached
		(
			Arr_SEs[_SoundEffectName],
			_SceneComponent
		);
	}
	else if (GEngine != nullptr) GEngine->AddOnScreenDebugMessage(-1, 2, FColor::Red, TEXT("SoundManagerSubsystem::PlaySoundAtLocation(): SE Not Exist!"));
}