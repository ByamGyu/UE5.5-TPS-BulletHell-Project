#include "AC_AllBuffBase.h"
#include "AllCharacterBase.h"
#include "MyPlayerController.h"
#include "UI_BuffDetailInfo.h"



UAC_AllBuffBase::UAC_AllBuffBase()
{
	PrimaryComponentTick.bCanEverTick = false;
}

void UAC_AllBuffBase::BeginPlay()
{
	Super::BeginPlay();


	// 버프 컴포넌트 적용 순서
	// 1. 버프 컴포넌트 생성
	// 2. 버프 컴포넌트 데이터 설정
	// 3. 버프 컴포넌트 캐릭터에 장착
	// 4. 버프 컴포넌트 활성화

	// 5. 버프 컴포넌트 적용 시간 이후 파괴
}

void UAC_AllBuffBase::SetOwnerCharacter(AActor* _OwnerCharacter)
{
	AAllCharacterBase* tmpCharacter = Cast<AAllCharacterBase>(_OwnerCharacter);
	if (IsValid(tmpCharacter))
	{
		OwnerCharacter = tmpCharacter;
	}
	else
	{
		DestroyComponent();
	}
}

void UAC_AllBuffBase::SetBuffDuration(int _BuffDuration)
{
	if (_BuffDuration < 0)
	{
		DestroyComponent();
	}
	else
	{
		BuffDuration = _BuffDuration;
	}
}

void UAC_AllBuffBase::AddBuffData(EBUFFTYPE _BuffType, float _BuffValue, bool _IsBuff)
{
	if (_BuffType == EBUFFTYPE::NONE || _BuffType == EBUFFTYPE::END) return;
	if (_BuffValue == 0.0f) return;


	FSTR_BuffInfo tmpBuffInfo;
	tmpBuffInfo.BuffType = _BuffType;
	tmpBuffInfo.BuffValue = _BuffValue;
	tmpBuffInfo.IsBuff = _IsBuff;

	Arr_Buffs.Add(tmpBuffInfo);
}

void UAC_AllBuffBase::TimerHandleFunc_SetDestroyTimer()
{
	if (OwnerCharacter != nullptr)
	{
		OwnerCharacter->GetWorldTimerManager().SetTimer
		(
			TimerHandle_DestroyTimer,
			this,
			&UAC_AllBuffBase::CheckBuffIsEnd,
			TickPeriod,
			true
		);
	}
}

void UAC_AllBuffBase::CheckBuffIsEnd()
{
	BuffDuration -= TickPeriod;


	if (BuffDuration <= 0.0f)
	{
		OwnerCharacter->GetWorldTimerManager().ClearTimer(TimerHandle_DestroyTimer);

		// 버프 UI 제거
		if (IsValid(CreatedUI_BuffDetaiInfo))
		{
			CreatedUI_BuffDetaiInfo->PlayAnim_SmoothOpacity(false);
			// (적용 완료) RemoveFromParent는 BP에서 애니메이션 재생 끝난 후 하도록 
		}

		ResetBuffs();
		DestroyComponent();
	}
}

void UAC_AllBuffBase::ActiveBuffs()
{
	if (IsValid(OwnerCharacter) == false)
	{
		// 액터 컴포넌트를 추가했는데, 대상이 유효하지 않을 경우 바로 파괴
		DestroyComponent();
	}
	if (Arr_Buffs.Num() == 0)
	{
		DestroyComponent();
	}


	AMyPlayerController* tmpController = Cast<AMyPlayerController>(OwnerCharacter->GetController());
	FSTR_BuffInfo tmpBuffInfo;
	for (int i = 0; i < Arr_Buffs.Num(); i++)
	{
		tmpBuffInfo = Arr_Buffs[i];

		// 캐릭터에 버프 실제 적용
		OwnerCharacter->ApplyBuffData(tmpBuffInfo.BuffType, tmpBuffInfo.BuffValue);

		// 캐릭터에 버프관련 UI 추가해주기
		if (tmpController != nullptr)
		{
			tmpController->UIBuffLists_AddBuffInfo(tmpBuffInfo.BuffType, tmpBuffInfo.BuffValue, tmpBuffInfo.IsBuff, this);
		}
	}


	TimerHandleFunc_SetDestroyTimer();
}

void UAC_AllBuffBase::ResetBuffs()
{
	if (IsValid(OwnerCharacter) == false)
	{
		DestroyComponent();
	}
	if (Arr_Buffs.Num() == 0)
	{
		DestroyComponent();
	}

	FSTR_BuffInfo tmpBuffInfo;
	for (int i = 0; i < Arr_Buffs.Num(); i++)
	{
		tmpBuffInfo = Arr_Buffs[i];

		OwnerCharacter->ApplyBuffData(tmpBuffInfo.BuffType, (tmpBuffInfo.BuffValue) * (-1));
	}
}

void UAC_AllBuffBase::SetTickPeriod(float _Value)
{
	if (_Value < 0.0f) _Value = 0.0f;

	TickPeriod = _Value;
}

void UAC_AllBuffBase::SetUIBuffDetailInfo(UUI_BuffDetailInfo* _UIBuffDetailInfo)
{
	if (IsValid(_UIBuffDetailInfo) == true)
	{
		CreatedUI_BuffDetaiInfo = _UIBuffDetailInfo;
	}
}