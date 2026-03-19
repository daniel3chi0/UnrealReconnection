// Fill out your copyright notice in the Description page of Project Settings.


#include "NetTestPlayerState.h"

#include "NetTest/NetTestCharacter.h"

void ANetTestPlayerState::OnDeactivated()
{
	if (const ANetTestCharacter* Character = GetPawn<ANetTestCharacter>())
	{
		DisConnectedPlayerData.Transform = Character->GetTransform();
		DisConnectedPlayerData.Health = Character->GetHealth();
		DisConnectedPlayerData.Pawn = GetPawn<ANetTestCharacter>();
		// Further pawn-related data can be pulled and stashed in here
	}

	/*if (APlayerController* PC = GetPlayerController())
	{
		// Handle players leaving the game
		if (!PC->Player)
		{
			PC->PawnLeavingGame();
		}
		else
		{
			PC->UnPossess();
		}
	}*/
}

void ANetTestPlayerState::OnReactivated()
{
	bReconnected = true;
}
