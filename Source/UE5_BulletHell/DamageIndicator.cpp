#include "DamageIndicator.h"
#include "Engine/World.h"
#include "Components/WidgetComponent.h"
#include "UI_DamageIndicator.h"



ADamageIndicator::ADamageIndicator()
{
	PrimaryActorTick.bCanEverTick = false;


	WidgetComponent = CreateDefaultSubobject<UWidgetComponent>(TEXT("WidgetComponent"));
	SetRootComponent(WidgetComponent);

	// 기본 설정은 여기서, 나머지는 BP에서
	WidgetComponent->SetWidgetSpace(EWidgetSpace::Screen);
	WidgetComponent->SetTwoSided(true);

	// 사용할 위젯 설정
	static ConstructorHelpers::FClassFinder<UUserWidget> DamageWidgetClass(TEXT("/Game/MyFolder/UI/BP_UI_DamageIndicator"));
	if (DamageWidgetClass.Succeeded())
	{
		WidgetComponent->SetWidgetClass(DamageWidgetClass.Class);
	}
}

void ADamageIndicator::BeginPlay()
{
	Super::BeginPlay();


	// UI 위젯 변수에 저장
	UUI_DamageIndicator* tmpUI = Cast<UUI_DamageIndicator>(WidgetComponent->GetUserWidgetObject());
	if (tmpUI != nullptr)
	{
		UI_DamageIndicator = tmpUI;
	}
}

void ADamageIndicator::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void ADamageIndicator::SetDamageText(int _Value)
{
	if (_Value < 0) _Value = 0;

	if (UI_DamageIndicator != nullptr)
	{
		UI_DamageIndicator->SetDamage(_Value);
	}
}

void ADamageIndicator::PlayUIAnim_MoveText(EUMGSequencePlayMode::Type _PlayMode)
{
	if (UI_DamageIndicator != nullptr)
	{
		UI_DamageIndicator->PlayAnim_MoveText(_PlayMode);
	}
}

void ADamageIndicator::SetActive(bool _Value)
{
	if (_Value == false)
	{
		GetWorld()->GetTimerManager().ClearTimer(TimerHandle_DeActive);

		IsActive = false;
		SetActorLocation(FVector::ZeroVector);
		GetRootComponent()->SetVisibility(false, true);
		PrimaryActorTick.bCanEverTick = false;
	}
	else if(_Value == true)
	{
		GetWorld()->GetTimerManager().SetTimer(
			TimerHandle_DeActive,
			this,
			&ADamageIndicator::RunDeActiveByTimer,
			1.5f,
			false
		);

		IsActive = true;
		GetRootComponent()->SetVisibility(true, true);
		PrimaryActorTick.bCanEverTick = false;
	}
}

void ADamageIndicator::TimerHandleFunction_RunDeActive()
{
	RunDeActiveByTimer();
}

void ADamageIndicator::RunDeActiveByTimer()
{
	SetActive(false);
}

