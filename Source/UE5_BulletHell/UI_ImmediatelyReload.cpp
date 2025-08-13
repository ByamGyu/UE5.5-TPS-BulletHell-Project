#include "UI_ImmediatelyReload.h"

#include "Components/ProgressBar.h"
#include <Engine/Engine.h>
#include "PlayerCharacter.h"



void UUI_ImmediatelyReload::NativeConstruct()
{
	Super::NativeConstruct(); // 빨간줄 그어져도 문제 없음


	if (Owner == nullptr)
	{
		Owner = Cast<APlayerCharacter>(GetOwningPlayerPawn());
	}
}

void UUI_ImmediatelyReload::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime); // 빨간줄 그어져도 문제 없음
}

void UUI_ImmediatelyReload::NativeDestruct()
{
	GetWorld()->GetTimerManager().ClearTimer(TimerHandle_ProgressbarFillUp);


	Super::NativeDestruct();
}

APlayerCharacter* UUI_ImmediatelyReload::GetOwnerVar()
{
	if (Owner == nullptr)
	{
		Owner = Cast<APlayerCharacter>(GetOwningPlayerPawn());
	}

	return Owner;
}

float UUI_ImmediatelyReload::GetProgressBarRatio()
{
	if (IsValid(PB_ReloadRatio) == true)
	{
		return PB_ReloadRatio->GetPercent();
	}

	return -1.0f;
}

void UUI_ImmediatelyReload::SetProgressBarRatio(float _BarRatio)
{
	if (IsValid(PB_ReloadRatio) == true)
	{
		if (_BarRatio > 1.0f) _BarRatio = 1.0f;
		if (_BarRatio < 0.0f) _BarRatio = 0.0f;

		CurRatio = _BarRatio;
		PB_ReloadRatio->SetPercent(_BarRatio);
	}
}

void UUI_ImmediatelyReload::RunProgressBarFillUp()
{
	// 초기화
	IsSuccess = false;
	CanControl = true;
	CurRatio = 0.0f;
	ChangeAllColor(IdleColor);
	GetWorld()->GetTimerManager().ClearTimer(TimerHandle_ProgressbarFillUp);

	PB_ReloadRatio->SetPercent(0.0f);


	GetWorld()->GetTimerManager().SetTimer
	(
		TimerHandle_ProgressbarFillUp,
		this,
		&UUI_ImmediatelyReload::ProgressBarFillUp,
		TimerRepeatTime,
		true
	);
}

void UUI_ImmediatelyReload::ProgressBarFillUp()
{
	CurRatio += RatioAddValue; // 원래는 재장전 시간 가져와서 계산해야함 지금은 임시
	PB_ReloadRatio->SetPercent(CurRatio);


	// 아직 클릭 버튼을 안누른 상태고, 프로그래스바 퍼센트가 성공 범위 내일 경우
	if ((CurRatio >= SuccessMinRatio && CurRatio <= SuccessMaxRatio) && CanControl == true)
	{
		//GEngine->AddOnScreenDebugMessage(-1, 1, FColor::Red, TEXT("UUI_ImmediatelyReload::ProgressBarFillUp: Yellow"));
		ChangeAllColor(SuccessColor);
	}
	// 아직 클릭 버튼을 안누른 상태고, 프로그래스바 퍼센트가 성공 범위 밖인 경우
	else if((CurRatio < SuccessMinRatio || CurRatio > SuccessMaxRatio) && CanControl == true)
	{
		//GEngine->AddOnScreenDebugMessage(-1, 1, FColor::Red, TEXT("UUI_ImmediatelyReload::ProgressBarFillUp: White"));
		ChangeAllColor(IdleColor);
	}
}

bool UUI_ImmediatelyReload::CheckReloadSuccess()
{
	bool tmpresult = false;
	CanControl = false;

	if (IsValid(PB_ReloadRatio) == true)
	{
		float tmpRatio = PB_ReloadRatio->GetPercent();

		// 즉시 재장전 성공
		if ((tmpRatio >= SuccessMinRatio && tmpRatio <= SuccessMaxRatio))
		{
			GetWorld()->GetTimerManager().ClearTimer(TimerHandle_ProgressbarFillUp);

			CurRatio = 1.0f;
			SetProgressBarRatio(1.0f);
			ChangeAllColor(SuccessColor);

			return true;
		}
	}
	
	// 즉시 재장전 실패
	return false;
}

void UUI_ImmediatelyReload::ChangeAllColor(FLinearColor _Color)
{
	ChangeAllColor_BPCall(_Color);
}

void UUI_ImmediatelyReload::PlayAnim_SmoothOpacity(bool _IsVisible, float _PlayRate)
{
	PlayAnim_SmoothOpacity_BPCall(_IsVisible, _PlayRate);
}