#include "MyPlayerState.h"



AMyPlayerState::AMyPlayerState()
{
	SetScore(0.0f);
}

void AMyPlayerState::AddScore(int32 _Value)
{
	int32 tmpScore = (int32)GetScore();
	tmpScore += _Value;

	SetScore(tmpScore);
}
