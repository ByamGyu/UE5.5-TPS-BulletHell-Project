#include "PlayerCharacter.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "GameFramework/Controller.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "MotionWarpingComponent.h"
#include "Kismet/KismetMathLibrary.h"
#include "MyPlayerController.h"

#include "NiagaraComponent.h"
#include "NiagaraFunctionLibrary.h"
#include "PlayerCharacterAnimInstance.h"

#include "InputActionValue.h"
#include "Engine/LocalPlayer.h"

#include "AllWeaponBase.h"
#include "Weapon_Rifle.h"
#include "Weapon_Shotgun.h"
#include "Weapon_PlayerCharacterSword.h"

#include "GrapplingHookTarget.h"
#include "GrapplingHook.h"
#include "CableComponent.h"

#include "MyMaths.h"

#include "AllItemBase.h"

#include "MyPlayerState.h"
#include "AC_AllBuffBase.h"



APlayerCharacter::APlayerCharacter()
{
	PrimaryActorTick.bCanEverTick = true;

	GetCapsuleComponent()->InitCapsuleSize(42.f, 96.0f);

	static ConstructorHelpers::FObjectFinder<USkeletalMesh> SM(TEXT("/Script/Engine.SkeletalMesh'/Game/ParagonWraith/Characters/Heroes/Wraith/Meshes/Wraith.Wraith'"));
	if (SM.Succeeded()) GetMesh()->SetSkeletalMesh(SM.Object);

	static ConstructorHelpers::FClassFinder<UPlayerCharacterAnimInstance> ABP(TEXT("/Script/Engine.AnimBlueprint'/Game/MyFolder/Characters/PlayerCharacter/ABP_PlayerCharacter.ABP_PlayerCharacter_C'"));
	if (ABP.Succeeded())
	{
		GetMesh()->SetAnimInstanceClass(ABP.Class);
		AnimInst = Cast<UPlayerCharacterAnimInstance>(GetMesh()->GetAnimInstance());
	}
	

	// Don't rotate when the controller rotates. Let that just affect the camera.
	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = true; // 여기 주의! (컨트롤러 Yaw 회전 적용 기능)
	bUseControllerRotationRoll = false;

	GetCharacterMovement()->bOrientRotationToMovement = false; // 여기 주의! (캐릭터 키 입력방향으로 회전 기능)
	GetCharacterMovement()->RotationRate = FRotator(0.0f, 500.0f, 0.0f);

	GetCharacterMovement()->JumpZVelocity = 500.f;
	GetCharacterMovement()->AirControl = 0.35f;
	GetCharacterMovement()->MaxWalkSpeed = 500.f;
	GetCharacterMovement()->MinAnalogWalkSpeed = 20.f;
	GetCharacterMovement()->BrakingDecelerationWalking = 2000.f;
	GetCharacterMovement()->BrakingDecelerationFalling = 1500.0f;

	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	CameraBoom->SetupAttachment(RootComponent);
	CameraBoom->TargetArmLength = 350.0f; // 디폴트: 400
	CameraBoom->bUsePawnControlRotation = true; // Rotate the arm based on the controller

	FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
	FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName); // Attach the camera to the end of the boom and let the boom adjust to match the controller orientation
	FollowCamera->bUsePawnControlRotation = false; // Camera does not rotate relative to arm


	// 기본 능력치 설정
	MaxHP = 100.0f;
	CurHP = MaxHP;
	HPRatio = CurHP / MaxHP;
	DefaultDamage = 10.0f;
	Damage = DefaultDamage;
	DefensiveRatio = 1.0f;

	// 기본 상태 및 장비 설정
	CurState = EPLAYER_STATE::IDLE;
	Cur_Equip = EEQUIPMENT_STATE::RIFLE;

	// 카메라 관련
	CameraBoomLength_Aim = 150.0f;
	CameraBoomLength_Origin = 350.0f;
	CameraBoomLengthChangeToAimTime_Cur = 0.0f;
	CameraBoomLengthChangeToOriginTime_Cur = 0.0f;
	CameraBoomLengthChangeTime_Total = 0.1f;

	// 대쉬 관련
	DashCoolTime = 1.25f;
	CanUseDash = true;
	StopDashTime = 0.45f;

	// 현재 장착한 무기 변수
	Weapon = nullptr;
	Weapon_Melee = nullptr;

	static ConstructorHelpers::FClassFinder<AWeapon_Rifle> BP_WeaponRifle(TEXT("/Game/MyFolder/Weapons/BP_Weapon_Rifle"));
	if (BP_WeaponRifle.Succeeded()) WeaponClass_Rifle = BP_WeaponRifle.Class;
	static ConstructorHelpers::FClassFinder<AWeapon_Shotgun> BP_WeaponShotgun(TEXT("/Game/MyFolder/Weapons/BP_Weapon_Shotgun"));
	if (BP_WeaponShotgun.Succeeded()) WeaponClass_Shotgun = BP_WeaponShotgun.Class;
	static ConstructorHelpers::FClassFinder<AWeapon_PlayerCharacterSword> BP_WeaponSword(TEXT("/Game/MyFolder/Weapons/BP_Weapon_Sword"));
	if (BP_WeaponSword.Succeeded()) WeaponClass_Sword = BP_WeaponSword.Class;


	// 장비 장착 소켓 위치
	WeaponSocketName_Rifle = FName(TEXT("hand_r_RifleSocket"));
	WeaponSocketName_Shotgun = FName(TEXT("hand_r_ShotgunSocket"));
	WeaponSocketName_Sword = FName(TEXT("hand_r_SwordSocekt"));

	// 그래플링 훅 관련
	GrapplingHookClass = AGrapplingHook::StaticClass();
	CC_GrapplingHook_Rope = CreateDefaultSubobject<UCableComponent>(TEXT("GrapplingHook_Cable"));
	CC_GrapplingHook_Rope->SetCollisionProfileName(FName("NoCollision"));
	CC_GrapplingHook_Rope->CableLength = 1.0f; // 짧아도 알아서 늘어남
	CC_GrapplingHook_Rope->CableWidth = 3.0f;
	CC_GrapplingHook_Rope->NumSegments = 1;
	GrapplingHook_Range = 5000.0f; // 50m 사거리
	GrapplingHook_TotalActorMoveTime = 0.20f;
}

void APlayerCharacter::BeginPlay()
{
	Super::BeginPlay();


	// 플레이어 컨트롤러 가져와서 저장하기
	MyPlayerController = Cast<AMyPlayerController>(UGameplayStatics::GetPlayerController(GetWorld(), 0));
	if (APlayerController* PlayerController = Cast<APlayerController>(Controller))
	{
		// "Engine/LocalPlayer.h" 필요
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PlayerController->GetLocalPlayer()))
		{
			Subsystem->AddMappingContext(DefaultMappingContext, 0);
		}
	}

	// 생성자에서 AnimInst를 설정하지 못했으면 여기서 다시 시도(생성자에서 왜 안되는지 모르겠음)
	if (AnimInst == nullptr) AnimInst = Cast<UPlayerCharacterAnimInstance>(GetMesh()->GetAnimInstance());


	if(Cur_Equip == EEQUIPMENT_STATE::RIFLE) EquipWeapon(WeaponClass_Rifle);
	else if(Cur_Equip == EEQUIPMENT_STATE::SHOTGUN) EquipWeapon(WeaponClass_Shotgun);
	EquipWeapon(WeaponClass_Sword);

	// 설정한 애니메이션들 TMap에 집어넣기
	// 라이플 발사
	AnimMontages.Add("AM_Rifle_Fire_Slow", LoadObject<UAnimMontage>(nullptr, TEXT("/Script/Engine.AnimMontage'/Game/ParagonWraith/Characters/Heroes/Wraith/Animations/AM_Rifle_Fire_Fast.AM_Rifle_Fire_Fast'")));

	// 샷건 발사
	AnimMontages.Add("AM_Shotgun_Fire_Hip", LoadObject<UAnimMontage>(nullptr, TEXT("/Script/Engine.AnimMontage'/Game/MyFolder/EditedAnimations/PlayerCharacter_Shotgun/AM_Shotgun_Fire_Hip.AM_Shotgun_Fire_Hip'")));

	// 근접 공격
	AnimMontages.Add("AM_MeleeAttack", LoadObject<UAnimMontage>(nullptr, TEXT("/Script/Engine.AnimMontage'/Game/MyFolder/EditedAnimations/PlayerCharacter_MeleeAttack/AM_PlayerCharacter_MeleeAttack.AM_PlayerCharacter_MeleeAttack'")));
	AnimMontages.Add("AM_MeleeAttack_Air", LoadObject<UAnimMontage>(nullptr, TEXT("/Script/Engine.AnimMontage'/Game/MyFolder/EditedAnimations/TEST/AM_PlayerCharacter_AirAttack_RemoveRoot.AM_PlayerCharacter_AirAttack_RemoveRoot'")));

	// 대쉬 8방향
	AnimMontages.Add("AM_Dash_F0", LoadObject<UAnimMontage>(nullptr, TEXT("/Script/Engine.AnimMontage'/Game/MyFolder/EditedAnimations/PlayerCharacter_Dash/Doge_Air_F_0_IPC_Montage.Doge_Air_F_0_IPC_Montage'")));
	AnimMontages.Add("AM_Dash_FR45", LoadObject<UAnimMontage>(nullptr, TEXT("/Script/Engine.AnimMontage'/Game/MyFolder/EditedAnimations/PlayerCharacter_Dash/Doge_Air_F_R_45_IPC_Montage.Doge_Air_F_R_45_IPC_Montage'")));
	AnimMontages.Add("AM_Dash_R90", LoadObject<UAnimMontage>(nullptr, TEXT("/Script/Engine.AnimMontage'/Game/MyFolder/EditedAnimations/PlayerCharacter_Dash/Dodge_Air_R_90_IPC_Montage.Dodge_Air_R_90_IPC_Montage'")));
	AnimMontages.Add("AM_Dash_FL45", LoadObject<UAnimMontage>(nullptr, TEXT("/Script/Engine.AnimMontage'/Game/MyFolder/EditedAnimations/PlayerCharacter_Dash/Doge_Air_F_L_45_IPC_Montage.Doge_Air_F_L_45_IPC_Montage'")));
	AnimMontages.Add("AM_Dash_L90", LoadObject<UAnimMontage>(nullptr, TEXT("/Script/Engine.AnimMontage'/Game/MyFolder/EditedAnimations/PlayerCharacter_Dash/Dodge_Air_L_90_IPC_Montage.Dodge_Air_L_90_IPC_Montage'")));
	AnimMontages.Add("AM_Dash_B0", LoadObject<UAnimMontage>(nullptr, TEXT("/Script/Engine.AnimMontage'/Game/MyFolder/EditedAnimations/PlayerCharacter_Dash/Dodge_Air_B_180_IPC_Montage.Dodge_Air_B_180_IPC_Montage'")));
	AnimMontages.Add("AM_Dash_BR45", LoadObject<UAnimMontage>(nullptr, TEXT("/Script/Engine.AnimMontage'/Game/MyFolder/EditedAnimations/PlayerCharacter_Dash/Dodge_Air_B_R_45_IPC_Montage.Dodge_Air_B_R_45_IPC_Montage'")));
	AnimMontages.Add("AM_Dash_BL45", LoadObject<UAnimMontage>(nullptr, TEXT("/Script/Engine.AnimMontage'/Game/MyFolder/EditedAnimations/PlayerCharacter_Dash/Dodge_Air_B_L_45_IPC_Montage.Dodge_Air_B_L_45_IPC_Montage'")));
	
	// 그래플링 훅
	AnimMontages.Add("AM_GrapplingHook_Move1", LoadObject<UAnimMontage>(nullptr, TEXT("/Script/Engine.AnimMontage'/Game/MyFolder/EditedAnimations/PlayerCharacter_GrapplingHook/AM_GrapplingHook_Move_F_1.AM_GrapplingHook_Move_F_1'")));
	AnimMontages.Add("AM_GrapplingHook_Move2", LoadObject<UAnimMontage>(nullptr, TEXT("/Script/Engine.AnimMontage'/Game/MyFolder/EditedAnimations/PlayerCharacter_GrapplingHook/AM_GrapplingHook_Move_F_2.AM_GrapplingHook_Move_F_2'")));
	AnimMontages.Add("AM_GrapplingHook_Throw_Ground", LoadObject<UAnimMontage>(nullptr, TEXT("/Script/Engine.AnimMontage'/Game/MyFolder/EditedAnimations/PlayerCharacter_GrapplingHook/AM_GrapplingHook_GroundThrow.AM_GrapplingHook_GroundThrow'")));
	AnimMontages.Add("AM_GrapplingHook_Throw_InAir", LoadObject<UAnimMontage>(nullptr, TEXT("/Script/Engine.AnimMontage'/Game/MyFolder/EditedAnimations/PlayerCharacter_GrapplingHook/AM_GrapplingHook_AirThrow.AM_GrapplingHook_AirThrow'")));


	// 죽음 및 부활 애니메이션
	AnimMontages.Add("AM_Death_Backwrad", LoadObject<UAnimMontage>(nullptr, TEXT("/Game/ParagonWraith/Characters/Heroes/Wraith/Animations/Death_Backward_Montage")));
	AnimMontages.Add("AM_Death_Forward", LoadObject<UAnimMontage>(nullptr, TEXT("/Game/ParagonWraith/Characters/Heroes/Wraith/Animations/Death_Forward_Montage")));
	AnimMontages.Add("AM_Revive", LoadObject<UAnimMontage>(nullptr, TEXT("/Game/ParagonWraith/Characters/Heroes/Wraith/Animations/Respawn_Montage"))); // 죽음 애니메이션은 애님인스턴스 스테이트머신으로?
	

	// 그래플링 훅 갈고리 액터 스폰하기
	AGrapplingHook* tmpGrapplingHook = GetWorld()->SpawnActor<AGrapplingHook>(GrapplingHookClass, FVector::ZeroVector, FRotator::ZeroRotator);
	if (tmpGrapplingHook != nullptr)
	{
		GrapplingHook_Body = tmpGrapplingHook;
		GrapplingHook_Body->SetOwner(this);
		GrapplingHook_Body->SetActorScale3D(FVector(0.30f, 0.30f, 0.30f));
		GrapplingHook_Body->AttachToActor(this, FAttachmentTransformRules::SnapToTargetNotIncludingScale, FName("GrapplingHook_Cable"));
		GrapplingHook_Body->GetMesh()->SetCollisionProfileName(FName("NoCollision"));
		GrapplingHook_Body->GetMesh()->SetVisibility(false);

		// 로프 컴포넌트가 있다면
		if (CC_GrapplingHook_Rope != nullptr)
		{
			// "Socket_Center"는 그래플링 훅의 갈고리 중심 소켓 이름
			// "GrapplingHook_Cable"은 플레이어 캐릭터 메시의 왼손 중앙 소켓 이름
			CC_GrapplingHook_Rope->SetVisibility(false);
			CC_GrapplingHook_Rope->AttachToComponent(this->GetMesh(), FAttachmentTransformRules::SnapToTargetNotIncludingScale, FName("GrapplingHook_Cable"));
			CC_GrapplingHook_Rope->SetAttachEndToComponent(GrapplingHook_Body->GetMesh(), FName("Socket_Center"));

			// 머티리얼 설정
			UMaterialInterface* tmpMaterial = LoadObject<UMaterialInterface>(nullptr, TEXT("/Game/ParagonProps/Turrets/Turrets_inhibitors/Materials/M_Turret_TCGem.M_Turret_TCGem"));
			if(tmpMaterial != nullptr) CC_GrapplingHook_Rope->SetMaterial(0, tmpMaterial);
		}
	}

	// 근거리 무기 감추고 원거리 무기 보이기
	SetVisibilityMeleeWeapon(false);
	SetVisibilityRangeWeapon(true);

	// 점수 설정하기
	MyPlayerState = GetPlayerState<AMyPlayerState>();
	if (MyPlayerState != nullptr)
	{
		MyPlayerState->SetScore(0);
		MyPlayerController->UIPlayerScore_SetScoreText(0);
	}
}

void APlayerCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void APlayerCharacter::SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);


	//if(GEngine != nullptr) GEngine->AddOnScreenDebugMessage(-1, 1, FColor::Red, TEXT("PlayerCharacter::SetupPlayerInputComponent"));

	if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent))
	{
		EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &APlayerCharacter::Move);
		EnhancedInputComponent->BindAction(LookAction, ETriggerEvent::Triggered, this, &APlayerCharacter::Look);
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Started, this, &ACharacter::Jump);
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Completed, this, &ACharacter::StopJumping);

		EnhancedInputComponent->BindAction(FireAction, ETriggerEvent::Triggered, this, &APlayerCharacter::Fire);
		EnhancedInputComponent->BindAction(AttackMeleeAction, ETriggerEvent::Started, this, &APlayerCharacter::Attack_Melee);
		EnhancedInputComponent->BindAction(AimAction, ETriggerEvent::Started, this, &APlayerCharacter::AimStart);
		EnhancedInputComponent->BindAction(AimAction, ETriggerEvent::Completed, this, &APlayerCharacter::AimStop);
		EnhancedInputComponent->BindAction(ReloadAction, ETriggerEvent::Started, this, &APlayerCharacter::WeaponReload);
		EnhancedInputComponent->BindAction(DashAction, ETriggerEvent::Started, this, &APlayerCharacter::Dash);
		EnhancedInputComponent->BindAction(GrapplingHookAction, ETriggerEvent::Started, this, &APlayerCharacter::PlayGrapplingHookAction);
		EnhancedInputComponent->BindAction(InteractAction, ETriggerEvent::Started, this, &APlayerCharacter::UseInteractedItem);

		EnhancedInputComponent->BindAction(TestInput, ETriggerEvent::Started, this, &APlayerCharacter::TestFunction);
	}
}

void APlayerCharacter::InitCurInputValue()
{
	if (MyPlayerController->IsInputKeyDown(FKey("W")) == true && MyPlayerController->IsInputKeyDown(FKey("S")) == false) CurForwardMoveInputValue = 1.0f;
	else if (MyPlayerController->IsInputKeyDown(FKey("W")) == false && MyPlayerController->IsInputKeyDown(FKey("S")) == true) CurForwardMoveInputValue = -1.0f;
	else if (MyPlayerController->IsInputKeyDown(FKey("W")) == false && MyPlayerController->IsInputKeyDown(FKey("S")) == false) CurForwardMoveInputValue = 0.0f;

	if (MyPlayerController->IsInputKeyDown(FKey("D")) == true && MyPlayerController->IsInputKeyDown(FKey("A")) == false) CurRightMoveInputValue = 1.0f;
	else if (MyPlayerController->IsInputKeyDown(FKey("D")) == false && MyPlayerController->IsInputKeyDown(FKey("A")) == true) CurRightMoveInputValue = -1.0f;
	else if (MyPlayerController->IsInputKeyDown(FKey("D")) == false && MyPlayerController->IsInputKeyDown(FKey("A")) == false) CurRightMoveInputValue = 0.0f;
}

void APlayerCharacter::TimerHandleFunc_RunGrapplingHookActorMove()
{
	GrapplingHook_HookActorCurMoveTime = 0.0f;

	GetWorld()->GetTimerManager().SetTimer(
		TimerHandle_MoveGrapplingHookActor,
		this,
		&APlayerCharacter::GrapplingHookActorMove,
		0.013f, // 75프레임
		true
	);
}

void APlayerCharacter::GrapplingHookActorMove()
{
	GrapplingHook_ActorStartLoc = this->GetMesh()->GetSocketLocation(FName("GrapplingHook_Cable"));
	GrapplingHook_ActorEndLoc = GrapplingHook_EndLoc;

	GrapplingHook_HookActorCurMoveTime += 0.013f;

	float MoveTimeRatio = GrapplingHook_HookActorCurMoveTime / GrapplingHook_HookActorMaxMoveTime;
	if (MoveTimeRatio > 1.0f)
	{
		MoveTimeRatio = 1.0f;
		GetWorld()->GetTimerManager().ClearTimer(TimerHandle_MoveGrapplingHookActor);
	}

	FVector NewLoc = FMath::Lerp(GrapplingHook_ActorStartLoc, GrapplingHook_ActorEndLoc, MoveTimeRatio);
	GrapplingHook_Body->SetActorLocation(NewLoc);
}

void APlayerCharacter::SetShowGrapplingHookActors(bool _Value)
{
	if (_Value == true)
	{
		CC_GrapplingHook_Rope->SetVisibility(true);
		GrapplingHook_Body->GetMesh()->SetVisibility(true);

		CC_GrapplingHook_Rope->SetActive(true, true);
	}
	else
	{
		CC_GrapplingHook_Rope->SetVisibility(false);
		GrapplingHook_Body->GetMesh()->SetVisibility(false);

		CC_GrapplingHook_Rope->SetActive(false, true);
	}
}

void APlayerCharacter::ChangeCameraBoomLength_Aim()
{
	// 이미 줌인 상태면 Clear
	if (GetCameraBoom()->TargetArmLength <= CameraBoomLength_Aim)
	{
		GetCameraBoom()->TargetArmLength = CameraBoomLength_Aim;
		GetWorld()->GetTimerManager().ClearTimer(TimerHandle_AimStart);
		return;
	}

	CameraBoomLengthChangeToAimTime_Cur += 0.0083; // 120프레임
	if (CameraBoomLengthChangeToAimTime_Cur >= CameraBoomLengthChangeTime_Total) CameraBoomLengthChangeToAimTime_Cur = CameraBoomLengthChangeTime_Total;

	float tmpLength = GetCameraBoom()->TargetArmLength;

	// 진행비율
	float TimeRatio = CameraBoomLengthChangeToAimTime_Cur / CameraBoomLengthChangeTime_Total;
	if (TimeRatio > 1.0f) TimeRatio = 1.0f;

	// 현재 길이에서 줌인 길이로 수정
	float NewLength = FMath::Lerp(tmpLength, CameraBoomLength_Aim, TimeRatio);
	GetCameraBoom()->TargetArmLength = NewLength;
}

void APlayerCharacter::ChangeCameraBoomLength_Origin()
{
	// 이미 줌아웃 상태면 Clear
	if (GetCameraBoom()->TargetArmLength == CameraBoomLength_Origin)
	{
		GetCameraBoom()->TargetArmLength = CameraBoomLength_Origin;
		GetWorld()->GetTimerManager().ClearTimer(TimerHandle_AimEnd);
		return;
	}

	CameraBoomLengthChangeToOriginTime_Cur += 0.0083; // 120프레임
	if (CameraBoomLengthChangeToOriginTime_Cur >= CameraBoomLengthChangeTime_Total) CameraBoomLengthChangeToOriginTime_Cur = CameraBoomLengthChangeTime_Total;

	float tmpLength = GetCameraBoom()->TargetArmLength;

	// 진행비율
	float TimeRatio = CameraBoomLengthChangeToOriginTime_Cur / CameraBoomLengthChangeTime_Total;
	if (TimeRatio > 1.0f) TimeRatio = 1.0f;

	// 원래 길이로 돌아가기
	float NewLength = FMath::Lerp(tmpLength, CameraBoomLength_Origin, TimeRatio);
	GetCameraBoom()->TargetArmLength = NewLength;
}

void APlayerCharacter::TimerHandleFunc_AimStart()
{
	GetWorld()->GetTimerManager().SetTimer(
		TimerHandle_AimStart,
		this,
		&APlayerCharacter::ChangeCameraBoomLength_Aim,
		0.013f, // 75프레임
		true
	);
}

void APlayerCharacter::TimerHandleFunc_AimEnd()
{
	GetWorld()->GetTimerManager().SetTimer(
		TimerHandle_AimEnd,
		this,
		&APlayerCharacter::ChangeCameraBoomLength_Origin,
		0.013f, // 75프레임
		true
	);
}

float APlayerCharacter::MyPlayAnimMontage(const FName _MontageName)
{
	UAnimMontage* tmpMontage = AnimMontages.FindRef(_MontageName);
	if (tmpMontage == nullptr)
	{
		FString tmpstr = _MontageName.ToString();
		if (GEngine != nullptr)
		{
			GEngine->AddOnScreenDebugMessage(-1, 3, FColor::Red, FString::Printf(TEXT("PlayerCharacter::PlayAnimMontage, MontageName: %s is nullptr!"), *tmpstr));
		}

		return 0.0f;
	}
	else
	{
		if (AnimInst != nullptr)
		{
			return AnimInst->Montage_Play(tmpMontage);
			
			//FString tmpstr = _MontageName.ToString();
			//GEngine->AddOnScreenDebugMessage(-1, 3, FColor::Red, FString::Printf(TEXT("PlayerCharacter::PlayAnimMontage, MontageName: %s Play Success!"), *tmpstr));
		}
		else
		{
			if (GEngine != nullptr)
			{
				GEngine->AddOnScreenDebugMessage(-1, 3, FColor::Red, TEXT("PlayerCharacter::PlayAnimMontage AnimInst Is nullptr!"));
			}

			return 0.0f;
		}
	}
}

void APlayerCharacter::TestFunction()
{
	GEngine->AddOnScreenDebugMessage(-1, 3, FColor::Red, TEXT("PlayerCharacter::TestFunction is Exceuted!"));


	Dead(FVector::ZeroVector, true);
}

void APlayerCharacter::SetState(EPLAYER_STATE _Value)
{
	if (CurState == _Value) return;
	else CurState = _Value;
}

void APlayerCharacter::SetEquipState(EEQUIPMENT_STATE _Value)
{
	if (Cur_Equip == _Value) return;
	else Cur_Equip = _Value;
}

void APlayerCharacter::SetWeapon(AAllWeaponBase* _Value)
{
	if (_Value == nullptr)
	{
		if (GEngine != nullptr) GEngine->AddOnScreenDebugMessage(-1, 3, FColor::Red, TEXT("PlayerCharacter::SetWeapon() _Value Is nullptr!"));
		return;
	}

	EEQUIPMENT_STATE EquipInfo = _Value->GetWeaponType();
	if (EquipInfo == EEQUIPMENT_STATE::RIFLE)
	{
		//if(GEngine != nullptr) GEngine->AddOnScreenDebugMessage(-1, 4, FColor::Orange, TEXT("PlayerCharacter::SetWeapon(): Weapon Type: Rifle"));
				
		Cur_Equip = EEQUIPMENT_STATE::RIFLE;
		_Value->AttachToComponent(GetMesh(), FAttachmentTransformRules::KeepRelativeTransform, WeaponSocketName_Rifle);
	}
	else if (EquipInfo == EEQUIPMENT_STATE::SHOTGUN)
	{
		//if(GEngine != nullptr) GEngine->AddOnScreenDebugMessage(-1, 4, FColor::Orange, TEXT("PlayerCharacter::SetWeapon(): Weapon Type: Shotgun"));

		Cur_Equip = EEQUIPMENT_STATE::SHOTGUN;
		_Value->AttachToComponent(GetMesh(), FAttachmentTransformRules::KeepRelativeTransform, WeaponSocketName_Shotgun);
	}
	else if (EquipInfo == EEQUIPMENT_STATE::SWORD)
	{
		//if(GEngine != nullptr) GEngine->AddOnScreenDebugMessage(-1, 4, FColor::Orange, TEXT("PlayerCharacter::SetWeapon(): Weapon Type: Sword"));

		// 기본 무장이라서 Cur_Equip = EEQUIPMENT_STATE::; 안함
		_Value->AttachToComponent(GetMesh(), FAttachmentTransformRules::KeepRelativeTransform, WeaponSocketName_Sword);
	}

	if (MyPlayerController != nullptr && Weapon != nullptr)
	{
		Weapon->SetOwnerPlayerCharacter(this);

		// 크로스헤어 이미지 경로 정보
		FString tmpIconPathCrossHair_OutLine = Weapon->GetIconPathCrosshair_OutLine();
		FString tmpIconPathCrossHair_Dot = Weapon->GetIconPathCrosshair_Dot();

		// 무기 탄창 정보
		int tmpMaxAmmo = Weapon->GetMaxAmmo();
		int tmpCurAmmo = Weapon->GetCurAmmo();

		// 크로스헤어 UI에 무기 정보 적용하기
		MyPlayerController->UICrossHair_SetWeaponCrossHair_OutLine(tmpIconPathCrossHair_OutLine);
		MyPlayerController->UICrossHair_SetWeaponCrossHair_Dot(tmpIconPathCrossHair_Dot);
		MyPlayerController->UICrossHair_SetWeaponInfo(tmpMaxAmmo, tmpCurAmmo);
	}
}

AAllWeaponBase* APlayerCharacter::GetWeapon()
{
	if (Weapon != nullptr) return Weapon;

	return nullptr;
}

AWeapon_PlayerCharacterSword* APlayerCharacter::GetWeaponMelee()
{
	if (Weapon_Melee != nullptr) return Weapon_Melee;

	return nullptr;
}

void APlayerCharacter::SetShowWeapons(const bool ShowRangeWeapon, const bool ShowMeleeWeapon)
{
	if (Weapon != nullptr) Weapon->GetMesh()->SetVisibility(ShowRangeWeapon);
	
	// if (Weapon_Melee->GetMesh()->SetVisibility(ShowMeleeWeapon);
}

float APlayerCharacter::GetAnimationLength(FName _MontageName)
{
	UAnimMontage* tmpMontage = AnimMontages.FindRef(_MontageName);
	if (IsValid(tmpMontage) == true)
	{
		return -1.0f;
	}
	else
	{
		return tmpMontage->GetPlayLength();
	}
}

void APlayerCharacter::Dead(FVector _AttackerLocation, bool _IsRandomPlayDeathAnim)
{
	Super::Dead(_AttackerLocation, _IsRandomPlayDeathAnim);


	if (AnimInst != nullptr)
	{
		SetState(EPLAYER_STATE::DEAD);


		if (GetMesh() != nullptr)
		{
			GetMesh()->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		}

		if (IsValid(MyPlayerController) == true)
		{
			// 입력 모드 및 마우스 커서 설정
			MyPlayerController->SetShowMouseCursor(true);
			MyPlayerController->SetInputMode_UIOnly();


			// 게임 오버 UI 말고 다른 UI 요소들 모두 숨기기			
			MyPlayerController->UIPlayerHUD_PlayAnimSmootOpacity(false, 1.0f);

			// 죽음 관련 UI 띄우기
			MyPlayerController->UIGameOverAndCountDown_SetVisibility(true);
			MyPlayerController->UIGameOverAndCountDown_PlayAnim_SmoothOpacity(true, 1.0f);
			MyPlayerController->UIGameOverAndCountDown_SetTimerText(10);
			MyPlayerController->UIGameOverAndCountDown_PlayAnim_CountDown();
		}
	}
	else GEngine->AddOnScreenDebugMessage(-1, 1, FColor::Red, TEXT("TPSCharacter:: AnimInst is nullptr!"));
}

void APlayerCharacter::Revive(bool _IsRecoverHP, bool _IsInitAllBuffs)
{
	SetState(EPLAYER_STATE::IDLE);


	// 부활 애니메이션 재생
	float tmpMontageLength = MyPlayAnimMontage(FName("AM_Revive"));
	// 부활 애니메이션 끝나면 조작 가능하게
	MyPlayerController->TimerHandleFunc_SetInputModeGameOnlyAfterTime(tmpMontageLength);
	// 일정 시간 무적 설정
	TimerHandleFunc_RunInvincibleDuringTime(tmpMontageLength + 1.5f);
	

	if (IsValid(MyPlayerState) == true)
	{
		AddScore(ReviveCost * (-1));
	}

	// 조건에 따라서 체력 회복
	if (_IsRecoverHP == true)
	{
		SetCurHP(GetMaxHP());
		UIHPBarUpdate();
	}

	// 조건에 따라서 모든 버프/디버프 초기화
	if (_IsInitAllBuffs == true)
	{
		ClearAllBuffs();
	}

	// UI 요소 원상 복구
	if (IsValid(MyPlayerController) == true)
	{
		// 입력 모드 및 마우스 커서 설정
		MyPlayerController->SetShowMouseCursor(false);
		// tmpMontageLength 시간 이후 입력 가능하게
		//MyPlayerController->SetInputMode_GameOnly();

		// UI 다시 복구
		MyPlayerController->UIGameOverAndCountDown_SetVisibility(false);
		MyPlayerController->UIGameOverAndCountDown_PlayAnim_SmoothOpacity(false, 1.0f);
		MyPlayerController->UIPlayerHUD_PlayAnimSmootOpacity(true, 1.0f);
	}
}

void APlayerCharacter::Fire()
{
	// 현재 상태 확인
	if (CurState == EPLAYER_STATE::DASH ||
		CurState == EPLAYER_STATE::RELOAD ||
		CurState == EPLAYER_STATE::ATTACK_MELEE ||
		CurState == EPLAYER_STATE::GRAPPLINGHOOK
		) return;


	if (Weapon != nullptr)
	{
		if (Cur_Equip == EEQUIPMENT_STATE::NONE)
		{
			if(GEngine != nullptr) GEngine->AddOnScreenDebugMessage(-1, 2, FColor::Red, TEXT("PlayerCharacter::Fire() No Equipment!!!"));
		}
		else if (Cur_Equip == EEQUIPMENT_STATE::RIFLE)
		{
			if (Weapon->GetCanFire() == true)
			{
				MyPlayAnimMontage("AM_Rifle_Fire_Slow");

				FVector tmpImpactLoc = MyLineTraceSingle();
				Weapon->WeaponFire(tmpImpactLoc, IsAiming, DamageMultiply);

				// UI_CrossHair의 탄창 정보 갱신하기 (플레이어컨트롤러로 조작하기)
				if (MyPlayerController != nullptr)
				{
					int tmpMaxAmmo = Weapon->GetMaxAmmo();
					int tmpCurAmmo = Weapon->GetCurAmmo();
					MyPlayerController->UICrossHair_SetBulletMagazineIndexInfo(tmpCurAmmo, true);

					// 크로스헤어 움직여주기
					MyPlayerController->UICrossHair_PlayAnimCrossHairMove(EUMGSequencePlayMode::Forward);
				}
			}
		}
		else if (Cur_Equip == EEQUIPMENT_STATE::SHOTGUN)
		{
			if (Weapon->GetCanFire() == true)
			{
				MyPlayAnimMontage("AM_Rifle_Fire_Slow");

				FVector tmpImpactLoc = MyLineTraceSingle();
				Weapon->WeaponFire(tmpImpactLoc, IsAiming, DamageMultiply);

				// UI_CrossHair의 정보 갱신하기 (플레이어컨트롤러로 조작하기)
				if (MyPlayerController != nullptr)
				{
					int tmpMaxAmmo = Weapon->GetMaxAmmo();
					int tmpCurAmmo = Weapon->GetCurAmmo();
					MyPlayerController->UICrossHair_SetBulletMagazineIndexInfo(tmpCurAmmo, true);

					// 크로스헤어 움직여주기
					MyPlayerController->UICrossHair_PlayAnimCrossHairMove(EUMGSequencePlayMode::Forward);
				}
			}
		};

		// 무기 즉시 재장전이 가능한 상태면 즉시 재장전 가능한지 확인해봄
		if (Weapon->GetCanImmediatelyReload() == true)
		{
			bool tmpSuccess = Weapon->CheckImmediatelyReload();
			//if (tmpSuccess == true) GEngine->AddOnScreenDebugMessage(-1, 1, FColor::Red, TEXT("APlayerCharacter::Fire: ImmeDiatelyReload: true"));
			//else GEngine->AddOnScreenDebugMessage(-1, 1, FColor::Red, TEXT("APlayerCharacter::Fire: ImmeDiatelyReload: false"));

			if (tmpSuccess == false) return;
		}
	}
}

void APlayerCharacter::Attack_Melee()
{
	// 현재 상태 확인
	if (CurState == EPLAYER_STATE::DASH ||
		CurState == EPLAYER_STATE::ATTACK_MELEE ||
		CurState == EPLAYER_STATE::GRAPPLINGHOOK
		) return;


	CanUseMeleeAttack = false;
	SetState(EPLAYER_STATE::ATTACK_MELEE);

	// 근접 공격 애니메이션 재생
	if (GetMovementComponent()->IsFalling() == false)
	{
		MyPlayAnimMontage("AM_MeleeAttack");
	}
	else
	{
		MyPlayAnimMontage("AM_MeleeAttack_Air");
	}

	SetVisibilityMeleeWeapon(true);
	SetVisibilityRangeWeapon(false);


	// 애니메이션 시간 뽑아오기
	float AnimLength = 0.0f;
	if (UAnimMontage** tmpAM = AnimMontages.Find("AM_MeleeAttack"))
	{
		AnimLength = (*tmpAM)->GetPlayLength();
	}

	TimerHandleFunc_InitMeleeAttackCoolTime(AnimLength);
}

void APlayerCharacter::AimStart()
{
	// 줌아웃 타이머가 켜있으면 꺼주기
	if (GetWorld()->GetTimerManager().IsTimerActive(TimerHandle_AimEnd))
	{
		GetWorld()->GetTimerManager().ClearTimer(TimerHandle_AimEnd);
	}

	if (AnimInst != nullptr)
	{
		if (CurState == EPLAYER_STATE::IDLE || CurState == EPLAYER_STATE::ATTACK_RANGE)
		{
			IsAiming = true;

			UPlayerCharacterAnimInstance* tmpAnim = Cast<UPlayerCharacterAnimInstance>(AnimInst);
			if (tmpAnim != nullptr)
			{
				tmpAnim->SetIsAim(true);
			}

			// 정면만 바라보게 하기
			bUseControllerRotationYaw = true;
			// 카메라 회전방향으로 돌지 못하게 하기
			//GetCharacterMovement()->bOrientRotationToMovement = false;
						
			CameraBoomLengthChangeToAimTime_Cur = 0.0f;

			TimerHandleFunc_AimStart();
		}
	}
	else if(GEngine != nullptr) GEngine->AddOnScreenDebugMessage(-1, 1, FColor::Red, TEXT("TPSCharacter:: AnimInst is nullptr!"));
}

void APlayerCharacter::AimStop()
{
	// 줌인 타이머가 켜있으면 꺼주기
	if (GetWorld()->GetTimerManager().IsTimerActive(TimerHandle_AimStart))
	{
		GetWorld()->GetTimerManager().ClearTimer(TimerHandle_AimStart);
	}

	if (AnimInst != nullptr)
	{
		IsAiming = false;
		UPlayerCharacterAnimInstance* tmpAnim = Cast<UPlayerCharacterAnimInstance>(AnimInst);
		if (tmpAnim != nullptr)
		{
			tmpAnim->SetIsAim(false);
		}

		bUseControllerRotationYaw = true;
		//GetCharacterMovement()->bOrientRotationToMovement = true;

		CameraBoomLengthChangeToOriginTime_Cur = 0.0f;

		TimerHandleFunc_AimEnd();
	}
	else GEngine->AddOnScreenDebugMessage(-1, 1, FColor::Red, TEXT("TPSCharacter:: AnimInst is nullptr!"));
}

void APlayerCharacter::WeaponReload()
{
	// 이번 프로젝트에서는 Returnal 방식으로 재장전을 하기 때문에 이 함수는 사용하지 않음

	//if (Weapon == nullptr || AnimInst == nullptr) return;
	//if (CurState == EPLAYER_STATE::DEAD) return;
	//if (CurState == EPLAYER_STATE::INTERACTION) return;
	//if (CurState == EPLAYER_STATE::GRAPPLINGHOOK) return;
}

void APlayerCharacter::Dash()
{
	if (MyPlayerController != nullptr)
	{
		// 이동키 입력이 없으면 return;
		if (MyPlayerController->IsInputKeyDown(FKey("W")) == false
			&& MyPlayerController->IsInputKeyDown(FKey("A")) == false
			&& MyPlayerController->IsInputKeyDown(FKey("S")) == false
			&& MyPlayerController->IsInputKeyDown(FKey("D")) == false
			) return;
	}
	if (CurState == EPLAYER_STATE::ATTACK_MELEE ||
		CurState == EPLAYER_STATE::GRAPPLINGHOOK) return;


	if (CanUseDash == true)
	{
		SetState(EPLAYER_STATE::DASH);

		CanUseDash = false;
		TimerHandleFunc_InitDashCoolTime();

		FVector tmpVector = FVector::ZeroVector;
		if (CurForwardMoveInputValue > 0.0f) tmpVector += this->GetActorForwardVector();
		else if (CurForwardMoveInputValue < 0.0f) tmpVector -= this->GetActorForwardVector();

		if (CurRightMoveInputValue > 0.0f) tmpVector += this->GetActorRightVector();
		else if (CurRightMoveInputValue < 0.0f) tmpVector -= this->GetActorRightVector();

		tmpVector = tmpVector.GetSafeNormal();

		float DashPower = 1750.0f;

		// 발사 직전 캐릭터 정지 및 기타 설정
		UCharacterMovementComponent* tmpMovementComp = GetCharacterMovement();
		if (tmpMovementComp != nullptr)
		{
			tmpMovementComp->StopMovementImmediately();
			tmpMovementComp->GravityScale = 0.0f;
			tmpMovementComp->BrakingFriction = 0.0f;
			tmpMovementComp->BrakingFrictionFactor = 0.0f;
		}

		// 캐릭터 발사
		this->LaunchCharacter(tmpVector * DashPower, false, false); // true, true
		this->bUseControllerRotationYaw = false;

		// 대쉬 끝나는 시점 (노티파이로 하던거 타이머 핸들로 전환함)
		TimerHandleFunc_StopDashTimer();
		
		DashInvincibleTime = 0.0f;

		// F0 대쉬
		if ((CurForwardMoveInputValue == 1 && CurRightMoveInputValue == 0) || (CurForwardMoveInputValue == 0 && CurRightMoveInputValue == 0))
		{
			DashInvincibleTime = MyPlayAnimMontage("AM_Dash_F0");
		}
		// FR45
		else if (CurForwardMoveInputValue == 1 && CurRightMoveInputValue == 1)
		{
			DashInvincibleTime = MyPlayAnimMontage("AM_Dash_FR45");
		}
		// R
		else if (CurForwardMoveInputValue == 0 && CurRightMoveInputValue == 1)
		{
			DashInvincibleTime = MyPlayAnimMontage("AM_Dash_R90");
		}
		// BR45
		else if (CurForwardMoveInputValue == -1 && CurRightMoveInputValue == 1)
		{
			DashInvincibleTime = MyPlayAnimMontage("AM_Dash_BR45");
		}
		// B
		else if (CurForwardMoveInputValue == -1 && CurRightMoveInputValue == 0)
		{
			DashInvincibleTime = MyPlayAnimMontage("AM_Dash_B0");
		}
		// BL45
		else if (CurForwardMoveInputValue == -1 && CurRightMoveInputValue == -1)
		{
			DashInvincibleTime = MyPlayAnimMontage("AM_Dash_BL45");
		}
		// L
		else if (CurForwardMoveInputValue == 0 && CurRightMoveInputValue == -1)
		{
			DashInvincibleTime = MyPlayAnimMontage("AM_Dash_L90");
		}
		// FL45
		else if (CurForwardMoveInputValue == 1 && CurRightMoveInputValue == -1)
		{
			DashInvincibleTime = MyPlayAnimMontage("AM_Dash_FL45");
		}

		// 무적 타이머 설정
		TimerHandleFunc_RunDashInvincibleTimer();
	}
}

void APlayerCharacter::PlayGrapplingHookAction()
{
	// G키 누른 후
	// 애니메이션 재생 + 선행 작업
	// 실질적인 계산들은 애님노티파이로 GrapplingHook이 호출됨

	if (CurState == EPLAYER_STATE::DASH || 
		CurState == EPLAYER_STATE::DEAD || 
		CurState == EPLAYER_STATE::JUMP
		) return;


	if (IsGrapplingHookMoveActive == true) return;

	// 목적지 위치 정보 + 타겟 확인
	GrapplingHook_StartLoc = GetActorLocation();
	GrapplingHook_EndLoc = FVector(0, 0, 0); // 초기화
	GrapplingHook_EndLoc = SphereTrace_GrapplingHook();
	float tmpDistance = FVector::Distance(GrapplingHook_StartLoc, GrapplingHook_EndLoc);

	// 그래플링 훅 위치가 이상하거나 너무 가까우면 실행하지 않음
	if (GrapplingHook_EndLoc == FVector(0, 0, 0) ||
		tmpDistance < 200.0f)
	{
		return;
	}

	if (GrapplingHook_EndLoc == FVector(0, 0, 0))
	{
		return;
	}

	// 그래플링 훅이 성공 했으면
	if (GrapplingHook_EndLoc != FVector(0, 0, 0))
	{
		// 발사 직전 캐릭터 정지 및 기타 설정
		UCharacterMovementComponent* tmpMovementComp = GetCharacterMovement();
		if (tmpMovementComp != nullptr)
		{
			tmpMovementComp->StopMovementImmediately();
		}
		else return;

		// 마우스로 캐릭터 회전 불가능하게
		bUseControllerRotationYaw = false;

		// 캐릭터를 타겟 방향으로 회전
		FRotator LookAtRotation = UKismetMathLibrary::FindLookAtRotation(GetActorLocation(), GrapplingHook_EndLoc);
		LookAtRotation.Pitch = 0.0f;
		LookAtRotation.Roll = 0.0f;
		SetActorRotation(LookAtRotation);

		// 모션 워프 관련 변수
		if (MotionWarpingComponent != nullptr)
		{
			FTransform WarpTargetTransform;
			WarpTargetTransform.SetLocation(GrapplingHook_EndLoc + FVector(0.0f, 0.0f, -70.0f));

			FRotator tmpRot = (GrapplingHook_EndLoc - GetActorLocation()).Rotation();
			tmpRot.Pitch = 0.0f;
			tmpRot.Roll = 0.0f;
			FQuat tmpQuat = tmpRot.Quaternion();
			WarpTargetTransform.SetRotation(tmpQuat);

			FName WarpTargetName = FName("WarpTarget");

			MotionWarpingComponent->AddOrUpdateWarpTargetFromTransform(WarpTargetName, WarpTargetTransform);
		}

		// 크래플링 훅 몸체와 로프 설정
		SetShowGrapplingHookActors(true);
		TimerHandleFunc_RunGrapplingHookActorMove();

		IsGrapplingHookMoveActive = true;

		// 애니메이션 재생 + 상태 설정
		SetState(EPLAYER_STATE::GRAPPLINGHOOK);
		// 땅에서 사용
		if (tmpMovementComp->IsFalling() == false) MyPlayAnimMontage("AM_GrapplingHook_Throw_Ground");
		// 공중에서 사용
		else MyPlayAnimMontage("AM_GrapplingHook_Throw_InAir");
	}
}

void APlayerCharacter::GrapplingHook_CharacterMove()
{
	// 콜리전 비활성화(무적 비스무리)
	SetActorEnableCollision(false);

	// 이동 중 못움직이게 설정
	GetCharacterMovement()->DisableMovement();

	// 목적지에 도착했으면 (타이머핸들로 교체)
	{
		// 콜리전 활성화
		SetActorEnableCollision(true);

		SetActorRotation(FRotator::ZeroRotator);
		// 마우스로 캐릭터 회전 다시 활성화
		bUseControllerRotationYaw = true;

		// 플레이어 움직일 수 있게 설정
		GetCharacterMovement()->SetMovementMode(EMovementMode::MOVE_Walking);
		SetState(EPLAYER_STATE::IDLE);

		// 변수 초기화
		CC_GrapplingHook_Rope->SetVisibility(false);
		GrapplingHook_Body->GetMesh()->SetVisibility(false);
		GrapplingHook_StartLoc = FVector::ZeroVector;
		GrapplingHook_EndLoc = FVector::ZeroVector;

		// 그래플링 훅 액터 변수 초기화
		GrapplingHook_Body->GetMesh()->SetVisibility(false);
		GrapplingHook_ActorStartLoc = FVector::ZeroVector;
		GrapplingHook_ActorEndLoc = FVector::ZeroVector;


		return;
	}
}

void APlayerCharacter::EquipWeapon(TSubclassOf<AAllWeaponBase> _WeaponClass)
{
	// 이미 무기를 들고있었으면 무기 정보를 변수에 담고 해당 무기 바닥에 떨구기(칼은 기본 무장이므로 예외)
	// 무기를 떨구지 말고, 무기는 삭제하고 아이템 형식으로 스폰하기
	if (IsValid(Weapon) && (_WeaponClass->IsChildOf(AWeapon_PlayerCharacterSword::StaticClass()) == false))
	{
		EEQUIPMENT_STATE tmpEquipmentState = Weapon->GetWeaponType();

		// BP로 만든 BP_AllItemBase 클래스 정보 가져오기
		static const FString BPAllItemBasePath = TEXT("/Game/MyFolder/Items/BP_AllItemBase.BP_AllItemBase_C");
		UClass* BPAllItemBaseClass = StaticLoadClass(AAllItemBase::StaticClass(), nullptr, *BPAllItemBasePath);

		// 스폰 위치 계산하기
		FVector tmpTraceStartLoc = GetActorLocation() + GetActorForwardVector() * 200.0f;
		FVector DownVec = GetActorUpVector() * (-1);
		FVector tmpTraceEndLoc = tmpTraceStartLoc + (DownVec * 100.0f);
		FVector tmpItemSpawnLoc;

		FHitResult HitResult;
		FCollisionQueryParams QueryParams;
		QueryParams.AddIgnoredActor(this);

		bool bHit = GetWorld()->LineTraceSingleByChannel
		(
			HitResult,
			tmpTraceStartLoc,
			tmpTraceEndLoc,
			ECC_Visibility,
			QueryParams
		);
		if (bHit == true)
		{
			tmpItemSpawnLoc = HitResult.ImpactPoint;
		}
		else
		{
			tmpItemSpawnLoc = HitResult.TraceEnd;
		}


		// BP_AllItemBase 스폰하기
		AAllItemBase* tmpWeaponItem = GetWorld()->SpawnActor<AAllItemBase>(BPAllItemBaseClass, tmpItemSpawnLoc, FRotator::ZeroRotator);
		// 스폰된 아이템에 데이터 채워넣기
		tmpWeaponItem->SetItemData(Weapon->GetItemDataTableRowHandle());
		// 스폰된 아이템에 채워넣은 데이터 UI에 갱신하기
		tmpWeaponItem->UpdateUIITemInfos();

		// 기존 무기 파괴
		Weapon->Destroy();
		Weapon = nullptr;
	}

	if (_WeaponClass->IsChildOf(AWeapon_Rifle::StaticClass()))
	{
		SetEquipState(EEQUIPMENT_STATE::RIFLE);

		if (GetMesh()->DoesSocketExist(WeaponSocketName_Rifle))
		{
			auto tmpWeapon = GetWorld()->SpawnActor<AWeapon_Rifle>(WeaponClass_Rifle, FVector::ZeroVector, FRotator::ZeroRotator);
			if (tmpWeapon != nullptr)
			{
				Weapon = tmpWeapon;
				tmpWeapon->SetOwner(this);
				SetWeapon(Weapon); // 장비 장착은 여기서 됨
				Weapon->SetOwnerPlayerCharacter(this);

				// UI에 탄창 정보 적용 (기존 탄창 정보는 BP에서 모두 지워주고 다시 채움)
				MyPlayerController->UICrossHair_SetBulletMagazineInfo(Weapon->GetMaxAmmo(), Weapon->GetCurAmmo());
			}
		}
	}
	else if (_WeaponClass->IsChildOf(AWeapon_Shotgun::StaticClass()))
	{
		SetEquipState(EEQUIPMENT_STATE::SHOTGUN);

		if (GetMesh()->DoesSocketExist(WeaponSocketName_Shotgun))
		{
			auto tmpWeapon = GetWorld()->SpawnActor<AWeapon_Shotgun>(WeaponClass_Shotgun, FVector::ZeroVector, FRotator::ZeroRotator);
			if (tmpWeapon != nullptr)
			{
				Weapon = tmpWeapon;
				tmpWeapon->SetOwner(this);
				SetWeapon(Weapon); // 장비 장착은 여기서 됨
				Weapon->SetOwnerPlayerCharacter(this);

				// UI에 탄창 정보 적용 (기존 탄창 정보는 BP에서 모두 지워주고 다시 채움)
				MyPlayerController->UICrossHair_SetBulletMagazineInfo(Weapon->GetMaxAmmo(), Weapon->GetCurAmmo());
			}
		}
	}
	else if (_WeaponClass->IsChildOf(AWeapon_PlayerCharacterSword::StaticClass()))
	{
		// 칼은 기본 무장이기 때문에 SetEquipState 안함

		if (GetMesh()->DoesSocketExist(WeaponSocketName_Sword))
		{
			auto tmpWeapon = GetWorld()->SpawnActor<AWeapon_PlayerCharacterSword>(WeaponClass_Sword, FVector::ZeroVector, FRotator::ZeroRotator);
			if (tmpWeapon != nullptr)
			{
				Weapon_Melee = tmpWeapon;
				tmpWeapon->SetOwner(this);
				SetWeapon(tmpWeapon);
			}
		}
	}
}

FVector APlayerCharacter::MyLineTraceSingle()
{
	// 매개변수가 nullptr이거나 Weapon 변수가 nullptr이면 return;
	if (Weapon == nullptr)
	{
		GEngine->AddOnScreenDebugMessage(-1, 1, FColor::Red, TEXT("PlayerCharacter::MyLineTraceSingle(): NoWeapon"));
		return FVector(0, 0, 0);
	}

	// 먼저 카메라를 기준으로 라인트레이스를 실행
	FHitResult HitResult;
	FCollisionQueryParams CollisionParams;

	FVector StartLoc;
	FVector ForwardVec;
	FVector EndLoc;

	StartLoc = GetFollowCamera()->GetComponentLocation();
	ForwardVec = GetFollowCamera()->GetForwardVector();
	EndLoc = StartLoc + (ForwardVec * 10000.0f); // 100m
	CollisionParams.AddIgnoredActor(this);
	//DrawDebugLine(GetWorld(), StartLoc, EndLoc, FColor::Green, false, 0.5f);

	bool bHit = GetWorld()->LineTraceSingleByChannel
	(
		HitResult,
		StartLoc,
		EndLoc,
		ECC_Visibility, // ECC_GameTraceChannel3 (PlayerAttack)
		CollisionParams
	);

	// 대상에 총질
	if (bHit == true)
	{
		// 디버그 박스 그리기
		//if (HitResult.GetActor() != nullptr)
		//{
		//	//DrawDebugSolidBox(
		//	// GetWorld(), 
		//	// HitResult.ImpactPoint, 
		//	// FVector(7.5f), 
		//	// FColor::Red, 
		//	// false, 
		//	// 0.5f
		//	// );
		//}

		return HitResult.ImpactPoint;
	}
	// == 아무 오브젝트도 없는 허공에 총질
	else if (bHit == false)
	{
		// 총구 위치
		FVector WeaponMuzzleSocketLoc = Weapon->GetMesh()->GetSocketLocation(FName("MuzzleFlash"));
		// 카메라 전방 방향 + 랜덤 무기 분산도 적용
		//FVector CameraForwardVec = GetFollowCamera()->GetForwardVector() + FVector(DispersionX, DispersionY, DispersionZ);

		// 정규분포 분산도 적용
		FVector CameraForwardVec;

		if (IsAiming == true) // 조준중이면 분산도 완화 적용
		{
			CameraForwardVec = MyMath::VRandConeNormalDistribution(GetFollowCamera()->GetForwardVector(), Weapon->GetDispersion() / 3, 3.0f);
		}
		else if (IsAiming == false) // 조준 안하면 분산도 그대로 적용
		{
			CameraForwardVec = MyMath::VRandConeNormalDistribution(GetFollowCamera()->GetForwardVector(), Weapon->GetDispersion(), 3.0f);
		}

		// 화면 중앙으로
		FVector tmpForwardVec = WeaponMuzzleSocketLoc + CameraForwardVec;

		return tmpForwardVec;
	}

	// 여기까지 오면 문제 있음
	return FVector::ZeroVector;
}

UPrimitiveComponent* APlayerCharacter::MyLineTraceSingle_ReturnPrimitiveComponent()
{
	// 매개변수가 nullptr이거나 Weapon 변수가 nullptr이면 return;
	if (Weapon == nullptr)
	{
		GEngine->AddOnScreenDebugMessage(-1, 1, FColor::Red, TEXT("TPSCharacter:: NoWeapon"));
		return nullptr;
	}

	// 먼저 카메라를 기준으로 라인트레이스를 실행
	FHitResult HitResult;
	FCollisionQueryParams CollisionParams;

	FVector StartLoc;
	FVector ForwardVec;
	FVector EndLoc;

	StartLoc = GetFollowCamera()->GetComponentLocation();
	ForwardVec = GetFollowCamera()->GetForwardVector();
	EndLoc = StartLoc + (ForwardVec * 10000.0f); // 100m
	CollisionParams.AddIgnoredActor(this);
	//DrawDebugLine(GetWorld(), StartLoc, EndLoc, FColor::Yellow, false, 2.0f);

	bool bHit = GetWorld()->LineTraceSingleByChannel
	(
		HitResult,
		StartLoc,
		EndLoc,
		ECC_GameTraceChannel9, // ECC_GameTraceChannel9 (GrapplingHookFire)
		CollisionParams
	);

	// 대상이 CharacterBaseAll 타입이면
	if (Cast<AAllCharacterBase>(HitResult.GetActor()) != nullptr)
	{
		return HitResult.GetComponent();
	}
	else // 대상이 CharacterBaseAll 타입이 아니거나 && 대상이 없으면(허공에 총질)
	{
		//GEngine->AddOnScreenDebugMessage(-1, 3, FColor::Yellow, TEXT("TPSCharacter:: MyLineTraceSingle_ReturnPrimitiveComponent Is Not Hit"));

		// 총구 위치
		FVector WeaponMuzzleSocketLoc = Weapon->GetMesh()->GetSocketLocation(FName("MuzzleFlash"));

		// 정규분포 분산도 적용
		FVector CameraForwardVec;

		if (IsAiming == true) // 조준중이면 분산도 완화 적용
		{
			CameraForwardVec = MyMath::VRandConeNormalDistribution(GetFollowCamera()->GetForwardVector(), Weapon->GetDispersion() / 3, 3.0f);
		}
		else if (IsAiming == false) // 조준 안하면 분산도 그대로 적용
		{
			CameraForwardVec = MyMath::VRandConeNormalDistribution(GetFollowCamera()->GetForwardVector(), Weapon->GetDispersion(), 3.0f);
		}

		// 화면 중앙으로
		FVector tmpForwardVec = WeaponMuzzleSocketLoc + CameraForwardVec;

		return nullptr;
	}

	// 여기까지 오면 문제 있음
	return nullptr;
}

FVector APlayerCharacter::SphereTrace_GrapplingHook()
{
	// 먼저 카메라를 기준으로 라인트레이스를 실행
	FHitResult HitResult;
	FCollisionQueryParams CollisionParams;

	FVector StartLoc;
	FVector ForwardVec;
	FVector EndLoc;

	// 기준점은 머리 위치 + 카메라 기준 약간 전방 방향 // 타겟이 너무 가까우면 그곳으로 이동하는 문제가 있음
	FVector tmpLoc = GetMesh()->GetSocketLocation(FName("GrapplingHookTraceStart")) + GetFollowCamera()->GetForwardVector() * 250.0f;
	StartLoc = tmpLoc;
	ForwardVec = GetFollowCamera()->GetForwardVector();
	EndLoc = StartLoc + (ForwardVec * GrapplingHook_Range); // 50m까지
	CollisionParams.AddIgnoredActor(this);
	//DrawDebugLine(GetWorld(), StartLoc, EndLoc, FColor::Green, false, 2.0f);


	TArray<AActor*> ActorsToNotTargeting;
	ActorsToNotTargeting.Add(this);
	bool bHit = UKismetSystemLibrary::SphereTraceSingle
	(
		GetWorld(),
		StartLoc,
		EndLoc,
		45.0f, // 100.0f로 오래 설정했음
		UEngineTypes::ConvertToTraceType(ECC_GameTraceChannel13), //ECC_GameTraceChannel13 // ETraceTypeQuery::TraceTypeQuery1
		false,
		ActorsToNotTargeting,
		EDrawDebugTrace::None, // EDrawDebugTrace::ForDuration
		HitResult,
		true,
		FLinearColor::Green,
		FLinearColor::Red,
		1.0f
	);

	if (bHit == true)
	{
		if (Cast<AGrapplingHookTarget>(HitResult.GetActor()) == nullptr) return FVector::ZeroVector;

		if (HitResult.GetActor() != nullptr)
		{
			//DrawDebugSolidBox(GetWorld(), HitResult.ImpactPoint, FVector(7.5f), FColor::Red, false, 2.0f);
		}

		return HitResult.GetActor()->GetActorLocation();
	}
	else return FVector(0.0f, 0.0f, 0.0f);
}

void APlayerCharacter::CalculateCurHPWithDamage(const int _Damage, const FVector _AttackerLoc, const FVector _AttackerUpVector, const FVector _AttackerRightVector)
{
	Super::CalculateCurHPWithDamage(_Damage, _AttackerLoc, _AttackerUpVector, _AttackerRightVector);
		

	UIHPBarUpdate();

	// 대미지로 들어오는 계산일 때만 오버레이 실행함
	if (_Damage < 0.0f)
	{
		ActiveDamagedOverlayMaterial();

		// 무적 시간 활성화
		if (HPRatio > 0.0f)
		{
			SetInvincibleTime(1.5f); // 무적 시간 변수 설정
			TimerHandleFunc_RunInvincibleDuringTime(InvincibleTime);
		}
	}
}

void APlayerCharacter::UIHPBarUpdate()
{
	if (MyPlayerController == nullptr) return;
	else
	{
		MyPlayerController->UIHPBar_UpdateHPBar(HPRatio);

		// 체력 비율에 따른 HPBar 깜빡임
		if (HPRatio < 0.5f && HPRatio > 0.0f)
		{
			MyPlayerController->UIHPBar_PlayAnim_HPBarGasping(true, EUMGSequencePlayMode::Forward);
		}
		else if (HPRatio <= 0.0f)
		{
			MyPlayerController->UIHPBar_PlayAnim_HPBarGasping(false, EUMGSequencePlayMode::Forward);
		}
		else if (HPRatio >= 0.5f)
		{
			MyPlayerController->UIHPBar_PlayAnim_HPBarGasping(false, EUMGSequencePlayMode::Forward);
		}
	}
}

void APlayerCharacter::TimerHandleFunc_InitMeleeAttackCoolTime(const float AnimLength)
{
	GetWorld()->GetTimerManager().SetTimer(
		TimerHandle_MeleeAttackCoolTime,
		this,
		&APlayerCharacter::InitMeleeAttackCoolTime,
		AnimLength,
		false
	);
}

void APlayerCharacter::InitMeleeAttackCoolTime()
{
	CanUseMeleeAttack = true;
	SetState(EPLAYER_STATE::IDLE);

	SetVisibilityMeleeWeapon(false);
	SetVisibilityRangeWeapon(true);

	GetWorld()->GetTimerManager().ClearTimer(TimerHandle_MeleeAttackCoolTime);
}

void APlayerCharacter::SetVisibilityMeleeWeapon(bool _Value)
{
	if (Weapon_Melee == nullptr) return;

	if(Weapon_Melee->GetMesh() != nullptr) Weapon_Melee->GetMesh()->SetVisibility(_Value);
	if(Weapon_Melee->GetSMesh() != nullptr) Weapon_Melee->GetSMesh()->SetVisibility(_Value);
}

void APlayerCharacter::SetVisibilityRangeWeapon(bool _Value)
{
	if (Weapon == nullptr) return;

	if(Weapon->GetMesh() != nullptr) Weapon->GetMesh()->SetVisibility(_Value);
	if(Weapon->GetSMesh() != nullptr) Weapon->GetSMesh()->SetVisibility(_Value);
}

void APlayerCharacter::TimerHandleFunc_InitDashCoolTime()
{
	GetWorld()->GetTimerManager().SetTimer(
		TimerHandle_DashCoolTime,
		this,
		&APlayerCharacter::InitDashCoolTime,
		DashCoolTime,
		false
	);
}

void APlayerCharacter::InitDashCoolTime()
{
	CanUseDash = true;

	GetWorld()->GetTimerManager().ClearTimer(TimerHandle_DashCoolTime);
}

void APlayerCharacter::TimerHandleFunc_StopDashTimer()
{
	GetWorld()->GetTimerManager().SetTimer(
		TimerHandle_StopDashTimer,
		this,
		&APlayerCharacter::StopDashTimer,
		StopDashTime,
		false
	);
}

void APlayerCharacter::StopDashTimer()
{
	UCharacterMovementComponent* tmpMovementComp = GetCharacterMovement();
	if (tmpMovementComp != nullptr)
	{
		tmpMovementComp->StopMovementImmediately();
		tmpMovementComp->GravityScale = 1.0f;
		tmpMovementComp->BrakingFriction = 2.0f;
		this->bUseControllerRotationYaw = true;		

		SetState(EPLAYER_STATE::IDLE);
	}

	GetWorld()->GetTimerManager().ClearTimer(TimerHandle_StopDashTimer);
}

void APlayerCharacter::TimerHandleFunc_RunDashInvincibleTimer()
{
	if (GetMesh() != nullptr)
	{
		GetMesh()->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	}


	GetWorld()->GetTimerManager().SetTimer(
		TimerHandle_DashInvincibleTimer,
		this,
		&APlayerCharacter::DashInvincibleTimer,
		DashInvincibleTime,
		false
	);
}

void APlayerCharacter::DashInvincibleTimer()
{
	if (GetMesh() != nullptr)
	{
		GetMesh()->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	}


	GetWorld()->GetTimerManager().ClearTimer(TimerHandle_DashInvincibleTimer);
}

void APlayerCharacter::SetMotionWarpingTarget(const AActor* _Target, FVector _Offset, bool _FollowTarget)
{
	Super::SetMotionWarpingTarget(_Target, _Offset, _FollowTarget);
}

void APlayerCharacter::SetActiveNSComponent(const bool _Value)
{

}

void APlayerCharacter::SetNiagaraComponentAsset(const UNiagaraSystem* _Value)
{

}

UNiagaraComponent* APlayerCharacter::GetNiagaraComponent()
{
	return nullptr;
}

void APlayerCharacter::SetInteractedItem(AAllItemBase* _Item)
{
	AAllItemBase* tmpActor = _Item;

	if (IsValid(tmpActor))
	{
		InteractedItem = tmpActor;
	}
	else
	{
		InteractedItem = nullptr;
	}
}

void APlayerCharacter::UseInteractedItem()
{
	//if (GEngine != nullptr)
	//{
	//	GEngine->AddOnScreenDebugMessage(-1, 1, FColor::Red, TEXT("PlayerCharacter::UseInteractedItem: Interaction Key Pressed"));
	//}

	if (IsValid(InteractedItem))
	{
		InteractedItem->ItemUse(this);
		
	}
}

void APlayerCharacter::ApplyBuffData(EBUFFTYPE _BuffType, float _BuffValue)
{
	Super::ApplyBuffData(_BuffType, _BuffValue);
}

void APlayerCharacter::ClearAllBuffs()
{
	for (int i = 0; i < Arr_Buffs.Num(); i++)
	{
		if (IsValid(Arr_Buffs[i]) == true)
		{
			Arr_Buffs[i]->ResetBuffs();
		}
	}
}

int32 APlayerCharacter::GetScore()
{
	int32 tmpScore = 0;

	if (MyPlayerState != nullptr)
	{
		tmpScore = MyPlayerState->GetScore();
	}

	return tmpScore;
}

void APlayerCharacter::SetScore(int32 _Value)
{
	if (MyPlayerState != nullptr)
	{
		MyPlayerState->SetScore(_Value);
	}

	if (MyPlayerController != nullptr)
	{
		MyPlayerController->UIPlayerScore_SetScoreText(_Value);
	}
}

void APlayerCharacter::AddScore(int32 _Value)
{
	int32 tmpScore = 0;
	bool tmpIsIncrease = false;

	if (_Value < 0) tmpIsIncrease = false;
	else if (_Value > 0) tmpIsIncrease = true;

	if (MyPlayerState != nullptr)
	{
		MyPlayerState->AddScore(_Value);
		tmpScore = MyPlayerState->GetScore();
	}

	if (MyPlayerController != nullptr)
	{
		MyPlayerController->UIPlayerScore_SetScoreText(tmpScore);

		if (_Value != 0)
		{
			MyPlayerController->UIPlayerScore_PlayAnim_AddScore(tmpIsIncrease);
		}
	}
}

void APlayerCharacter::Move(const FInputActionValue& Value)
{
	// input is a Vector2D
	FVector2D MovementVector = Value.Get<FVector2D>();

	//GEngine->AddOnScreenDebugMessage(-1, 1, FColor::Red, TEXT("PlayerCharacter.cpp::Move"));

	if (Controller != nullptr)
	{
		// find out which way is forward
		const FRotator Rotation = Controller->GetControlRotation();
		const FRotator YawRotation(0, Rotation.Yaw, 0);

		const FVector ForwardDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);
		const FVector RightDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);

		AddMovementInput(ForwardDirection, MovementVector.Y);
		AddMovementInput(RightDirection, MovementVector.X);

		// =================================================

		CurForwardMoveInputValue = MovementVector.Y;
		CurRightMoveInputValue = MovementVector.X;
	}
	else GEngine->AddOnScreenDebugMessage(-1, 1, FColor::Red, TEXT("PlayerCharacter.cpp::Controller Is nullptr"));
}

void APlayerCharacter::Look(const FInputActionValue& Value)
{
	// input is a Vector2D
	FVector2D LookAxisVector = Value.Get<FVector2D>();

	if (Controller != nullptr)
	{
		// add yaw and pitch input to controller
		AddControllerYawInput(LookAxisVector.X);
		AddControllerPitchInput(LookAxisVector.Y);
	}
}

void APlayerCharacter::Jump()
{
	if (CurState == EPLAYER_STATE::DASH ||
		CurState == EPLAYER_STATE::DEAD ||
		CurState == EPLAYER_STATE::ATTACK_MELEE ||
		CurState == EPLAYER_STATE::GRAPPLINGHOOK
		) return;


	Super::Jump();
}