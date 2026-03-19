// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "NetTestPlayerState.h"
#include "GameFramework/GameMode.h"
#include "NetTestGameMode.generated.h"

UCLASS(minimalapi)
class ANetTestGameMode : public AGameMode
{
	GENERATED_BODY()

public:
	ANetTestGameMode();

	virtual void AddInactivePlayer(APlayerState* PlayerState, APlayerController* PC) override;

	virtual void RestartPlayer(AController* NewPlayer) override;

	//virtual void RestartPlayerAtPlayerStart(AController* NewPlayer, AActor* StartSpot) override;

	virtual bool HasMatchStarted() const override;

	//APawn* FindInactivePawn(AController* PC);

	void ReconnectRevertPlayerAttribute(AController* NewPlayer, FDisConnectedPlayerData DisConnectedPlayerData);

protected:

	virtual void OnPostLogin(AController* NewPlayer) override;

public:
	UPROPERTY()
	TArray<TObjectPtr<class APawn>> InactivePawnArray;
};



