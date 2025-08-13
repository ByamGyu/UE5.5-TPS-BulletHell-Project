#include "AllWeaponBase.h"
#include "ObjectPoolSubsystem.h"
#include "SoundManagerSubsystem.h"
#include "EffectManagerSubsystem.h"
#include "Engine/GameInstance.h"
#include "PlayerCharacter.h"
#include "MyPlayerController.h"



AAllWeaponBase::AAllWeaponBase()
	:WeaponType(EEQUIPMENT_STATE::NONE),
	MaxAmmo(0),
	CurAmmo(MaxAmmo),
	ReloadTime(0.0f),
	FireIntervalTime(0.0f),
	CanFire(true),
	CanReload(true),
	Dispersion(0.0f),
	Exponent(0.0f),
	ObjectPoolSubsystem(nullptr)
{
	PrimaryActorTick.bCanEverTick = false;


	Mesh = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("Mesh"));
	Mesh->SetWorldRotation(FRotator(0.0f, 0.0f, 0.0f));
	RootComponent = Mesh;
}

void AAllWeaponBase::BeginPlay()
{
	Super::BeginPlay();
	

	ObjectPoolSubsystem = GetWorld()->GetSubsystem<UObjectPoolSubsystem>();
	SoundManagerSubsystem = GetGameInstance()->GetSubsystem<USoundManagerSubsystem>();
	EffectManagerSubsystem = GetGameInstance()->GetSubsystem<UEffectManagerSubsystem>();


	static const FSoftObjectPath Path(TEXT("/Game/MyFolder/DataTables/DT_WeaponInfo"));
	DT_WeaponInfo = Cast<UDataTable>(StaticLoadObject(UDataTable::StaticClass(), nullptr, *Path.ToString()));
	if (!DT_WeaponInfo && GEngine)
	{
		GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Red, TEXT("AllWeaponBase::BeginPlay: Failed to load DT_WeaponInfo"));
	}


	if (DT_WeaponInfo != nullptr)
	{
		FSTR_WeaponInfo* tmpWeaponInfo;
		tmpWeaponInfo = DT_WeaponInfo->FindRow<FSTR_WeaponInfo>(WeaponName, FString(""));


		if (tmpWeaponInfo != nullptr)
		{
			if (tmpWeaponInfo->BulletClass != nullptr) BulletClass = tmpWeaponInfo->BulletClass;

			if (tmpWeaponInfo->DamageMultiply != -1.0f)	DamageMultiply = tmpWeaponInfo->DamageMultiply;
			if (tmpWeaponInfo->MaxAmmo != -1)
			{
				MaxAmmo = tmpWeaponInfo->MaxAmmo;
				CurAmmo = MaxAmmo;
			}
			if (tmpWeaponInfo->Dispersion != -1.0f) Dispersion = tmpWeaponInfo->Dispersion;
			if (tmpWeaponInfo->Exponent != -1.0f) Exponent = tmpWeaponInfo->Exponent;
			if (tmpWeaponInfo->RangeAttackInterval != -1.0f) FireIntervalTime = tmpWeaponInfo->RangeAttackInterval;

			//if (tmpWeaponInfo->IconPath_Weapon != FString("")) IconPath_Weapon = tmpWeaponInfo->IconPath_Weapon;
			if (tmpWeaponInfo->IconPath_Crosshair_OutLine != FString("")) IconPath_Crosshair_OutLine = tmpWeaponInfo->IconPath_Crosshair_OutLine;
			if (tmpWeaponInfo->IconPath_Crosshair_Dot != FString("")) IconPath_Crosshair_Dot = tmpWeaponInfo->IconPath_Crosshair_Dot;

			if (tmpWeaponInfo->DTRowHandle_AboutDTItemInfo.DataTable != nullptr)
			{
				DTRowHandle_AboutDTItemInfo = tmpWeaponInfo->DTRowHandle_AboutDTItemInfo;
			}
		}
	}

	if (Mesh != nullptr)
	{
		Mesh->SetCollisionProfileName(TEXT("NoCollision"));
		Mesh->CastShadow = true;
	}
}

void AAllWeaponBase::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void AAllWeaponBase::TimerHandleFunc_UpdateCanFire()
{
	if (CurAmmo <= 0)
	{
		GetWorld()->GetTimerManager().ClearTimer(TimerHandle_UpdateCanFire);
		return;
	}

	GetWorld()->GetTimerManager().SetTimer(
		TimerHandle_UpdateCanFire,
		this,
		&AAllWeaponBase::UpdateCanFire,
		FireIntervalTime,
		false
	);
}

void AAllWeaponBase::UpdateCanFire()
{
	//if(GEngine != nullptr) GEngine->AddOnScreenDebugMessage(-1, 2, FColor::Green, TEXT("AllWeaponBase::UpdateCanFire()"));
	

	GetWorld()->GetTimerManager().ClearTimer(TimerHandle_UpdateCanFire);
	SetCanFire(true);
}

void AAllWeaponBase::TimerHandleFunc_RunsequentiallyReload()
{
	GetWorld()->GetTimerManager().ClearTimer(TimerHandle_DelaySequentiallyReload);

	float tmptimeinterval = ReloadTime / (float)MaxAmmo;
	if (tmptimeinterval >= 1.5f) tmptimeinterval = 1.5f;

	//if (GEngine != nullptr) GEngine->AddOnScreenDebugMessage(-1, 2, FColor::Green, TEXT("AllWeaponBase::TimerHandleFunc_RunsequentiallyReload(): tmptimeinterval: ") + FString::SanitizeFloat(tmptimeinterval));

	GetWorld()->GetTimerManager().SetTimer(
		TimerHandle_SequentiallyReload,
		this,
		&AAllWeaponBase::RunsequentiallyReload,
		tmptimeinterval,
		true
	);
}

void AAllWeaponBase::RunsequentiallyReload()
{
	if (CurAmmo < MaxAmmo)
	{
		CurAmmo++;

		if (OwnerPlayer != nullptr)
		{
			if (OwnerController != nullptr)
			{
				OwnerController->UICrossHair_SetBulletMagazineIndexInfo(CurAmmo, false);
			}
			else
			{
				AMyPlayerController* tmpPlayerController = Cast<AMyPlayerController>(OwnerPlayer->GetController());
				if (tmpPlayerController != nullptr)
				{
					OwnerController = tmpPlayerController;
					OwnerController->UICrossHair_SetBulletMagazineIndexInfo(CurAmmo, false);
				}
			}
		}

		if (CurAmmo >= MaxAmmo)
		{
			GetWorld()->GetTimerManager().ClearTimer(TimerHandle_SequentiallyReload);
		}
	}
	else
	{
		GetWorld()->GetTimerManager().ClearTimer(TimerHandle_SequentiallyReload);
	}
}

void AAllWeaponBase::TimerHandleFunc_RunAutoReload()
{
	// 순차 재정전은 멈추게 하기
	GetWorld()->GetTimerManager().ClearTimer(TimerHandle_DelaySequentiallyReload);

	// 무기 전체 재장전 시작
	GetWorld()->GetTimerManager().SetTimer(
		TimerHandle_AutoReload,
		this,
		&AAllWeaponBase::RunAutoReload,
		ReloadTime,
		false
	);

	TimerHandleFunc_RunSetCanImmediatelyReload();

	// 빠른 재장전 UI 설정하고 실행하기
	if (IsValid(OwnerController) == true)
	{
		// 즉시 보이게 하기
		OwnerController->UIImmediatelyReload_PlayAnim_SmoothOpacity(true, 5.0f);

		// 색상 설정
		FLinearColor tmpColor = OwnerController->UIImmediatelyReload_GetIdleColor();
		OwnerController->UIImmediatelyReload_ChangeAllColor(tmpColor);

		// 컨트롤 가능 변수 설정
		OwnerController->UIImmediatelyReload_SetCanControl(true);
		OwnerController->UIImmediatelyReload_SetIsSuccess(false);

		// 프로그래스바 차오르는 수치 계산하고 적용하기
		float tmpValue = (1.0f / ReloadTime) * OwnerController->UIImmediatelyReload_GetTimerRepeatTime();
		OwnerController->UIImmediatelyReload_SetRatioAddValue(tmpValue);

		// 프로그래스바 초기화 이후 조금씩 차게 하기
		OwnerController->UIImmediatelyReload_SetCurRatio(0.0f);
		OwnerController->UIImmediatelyReload_RunProgressBarFillUp();

		// 모든 설정이 끝났으면 UI 보이게 하기
		OwnerController->UIImmediatelyReload_SetVisibility(ESlateVisibility::HitTestInvisible);
	}
}

void AAllWeaponBase::RunAutoReload()
{
	GetWorld()->GetTimerManager().ClearTimer(TimerHandle_SequentiallyReload);
	CanImmediatelyReload = false;


	if (CurAmmo < MaxAmmo)
	{
		CurAmmo = MaxAmmo;
		CanFire = true;
		

		if (OwnerPlayer != nullptr)
		{
			if (OwnerController != nullptr)
			{
				OwnerController->UICrossHair_ReloadAllBullets();
				OwnerController->UIImmediatelyReload_PlayAnim_SmoothOpacity(false, 1.0f);
			}
		}
	}
}

void AAllWeaponBase::TimerHandleFunc_RunSetCanImmediatelyReload()
{
	GetWorld()->GetTimerManager().SetTimer(
		TimerHandle_SetCanImmediatelyReload,
		this,
		&AAllWeaponBase::SetCanImmediatelyReload,
		0.5f, // 좀 넉넉하게, 즉시 재장전 바로 눌리지 않게
		false
	);
}

void AAllWeaponBase::SetCanImmediatelyReload()
{
	GetWorld()->GetTimerManager().ClearTimer(TimerHandle_SetCanImmediatelyReload);

	CanImmediatelyReload = true;
}

void AAllWeaponBase::TimerHandleFunc_DelaySequentiallyReload()
{
	GetWorld()->GetTimerManager().SetTimer(
		TimerHandle_DelaySequentiallyReload,
		this,
		&AAllWeaponBase::TimerHandleFunc_RunsequentiallyReload,
		FireIntervalTime * 3.0f,
		false
	);
}

void AAllWeaponBase::SetOwnerPlayerCharacter(AActor* _PlayerCharacter)
{
	if (_PlayerCharacter != nullptr)
	{
		APlayerCharacter* tmpPlayer = Cast<APlayerCharacter>(_PlayerCharacter);
		if (tmpPlayer != nullptr)
		{
			OwnerPlayer = tmpPlayer;

			AMyPlayerController* tmpPlayerController = Cast<AMyPlayerController>(OwnerPlayer->GetController());
			if (tmpPlayerController != nullptr)
			{
				OwnerController = tmpPlayerController;
			}
		}
	}
}

UDataTable* AAllWeaponBase::GetWeaponDT()
{
	if (DT_WeaponInfo != nullptr) return DT_WeaponInfo;

	return nullptr;
}

FDataTableRowHandle AAllWeaponBase::GetItemDataTableRowHandle()
{
	return DTRowHandle_AboutDTItemInfo;
}

void AAllWeaponBase::AddDamageMultiply(int _Value)
{
	DamageMultiply += _Value;
}

void AAllWeaponBase::SetCurAmmo(int _Value)
{
	if (_Value < 0)
	{
		CanFire = false;
		return;
	}

	if (_Value > MaxAmmo)
	{
		_Value = MaxAmmo;
		CanFire = true;
	}

	CurAmmo = _Value;
}

void AAllWeaponBase::AddAmmo(int _Value)
{
	CurAmmo += _Value;

	if (CurAmmo > MaxAmmo) CurAmmo = MaxAmmo;
	else if (CurAmmo < 0)
	{
		CurAmmo = 0;
		CanFire = false;
	}
}

void AAllWeaponBase::WeaponFire(FVector _ImpactLocation, bool _IsAiming, float _DamageMultiply)
{
	// 총을 못 쏘는 경우들
	if (CurAmmo <= 0)
	{
		return;
	}
	else
	{
		CurAmmo--;
		CanFire = false;
		TimerHandleFunc_UpdateCanFire();

		// 발사하면 자동 재장전 끊기게 하는 코드
		GetWorld()->GetTimerManager().ClearTimer(TimerHandle_SequentiallyReload);

		if (CurAmmo > 0)
		{
			GetWorld()->GetTimerManager().ClearTimer(TimerHandle_AutoReload);

			// 순차 재장전
			TimerHandleFunc_DelaySequentiallyReload();
		}
		else if (CurAmmo <= 0)
		{
			// 완전 재장전
			TimerHandleFunc_RunAutoReload();
		}
	}

	if (_ImpactLocation == FVector(0, 0, 0))
	{
		if (GEngine != nullptr) GEngine->AddOnScreenDebugMessage(-1, 2, FColor::Green, TEXT("AllWeaponBase::WeaponFire: Aimming At FVector(0, 0, 0)"));
		return;
	}

	// UI 탄창 관련
	if (OwnerPlayer != nullptr)
	{
		if (OwnerController != nullptr)
		{
			OwnerController->UICrossHair_SetBulletMagazineIndexInfo(CurAmmo, true);
		}
		else
		{
			AMyPlayerController* tmpPlayerController = Cast<AMyPlayerController>(OwnerPlayer->GetController());
			if (tmpPlayerController != nullptr)
			{
				OwnerController = tmpPlayerController;
				OwnerController->UICrossHair_SetBulletMagazineIndexInfo(CurAmmo, true);
			}
		}
	}
		

	FHitResult HitResult;
	FCollisionQueryParams CollisionParams;
	CollisionParams.AddIgnoredActor(this);

	FVector StartLoc;
	FVector EndLoc;

	// 무기 총구에서 라인트레이스 발사
	FVector CurDir; // 소켓에서 목표 방향

	if (GetMesh()->DoesSocketExist("MuzzleFlash") == true)
	{
		StartLoc = GetMesh()->GetSocketLocation("MuzzleFlash");
		CurDir = (_ImpactLocation - StartLoc).GetSafeNormal();
		EndLoc = StartLoc + (CurDir * 10000.0f);
	}

	bool bHit = GetWorld()->LineTraceSingleByChannel
	(
		HitResult,
		StartLoc,
		EndLoc,
		ECC_Visibility,
		CollisionParams
	);

	//DrawDebugLine(GetWorld(), StartLoc, EndLoc, FColor::Green, false, 0.5f);

	// 실제 탄환 발사는 자식 클래스에서 해야함(각종 전용 데이터가 자식에 있음)
}

bool AAllWeaponBase::CheckImmediatelyReload()
{
	if (OwnerController->UIImmediatelyReload_GetCanControl() == true)
	{
		bool tmpSuccess = OwnerController->UIImmediatelyReload_CheckReloadSuccess();
		if (tmpSuccess == true)
		{
			GetWorld()->GetTimerManager().ClearTimer(TimerHandle_SetCanImmediatelyReload);

			CanFire = true;
			CanImmediatelyReload = false;

			FLinearColor tmpColor = OwnerController->UIImmediatelyReload_GetSuccessColor();
			OwnerController->UIImmediatelyReload_ChangeAllColor(tmpColor);
			OwnerController->UIImmediatelyReload_SetCurRatio(1.0f);
			OwnerController->UIImmediatelyReload_SetCanControl(false);

			RunAutoReload();

			return true;
		}
		else
		{
			GetWorld()->GetTimerManager().ClearTimer(TimerHandle_SetCanImmediatelyReload);

			CanFire = false;
			CanImmediatelyReload = false;

			FLinearColor tmpColor = OwnerController->UIImmediatelyReload_GetFailColor();
			OwnerController->UIImmediatelyReload_ChangeAllColor(tmpColor);
			OwnerController->UIImmediatelyReload_SetCanControl(false);
			return false;
		}
	}

	return false;
}

FString AAllWeaponBase::GetIconPathWeapon()
{
	if (IconPath_Weapon != FString("")) return IconPath_Weapon;

	return FString("");
}

FString AAllWeaponBase::GetIconPathCrosshair_OutLine()
{
	if (IconPath_Crosshair_OutLine != FString("")) return IconPath_Crosshair_OutLine;

	return FString("");
}

FString AAllWeaponBase::GetIconPathCrosshair_Dot()
{
	if (IconPath_Crosshair_Dot != FString("")) return IconPath_Crosshair_Dot;

	return FString();
}

