// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerState.h"
#include "NetTestPlayerState.generated.h"

USTRUCT()
struct FDisConnectedPlayerData
{
	GENERATED_BODY()

public:
	UPROPERTY()
	FTransform Transform;

	UPROPERTY()
	float Health;

	UPROPERTY()
	TObjectPtr<APawn> Pawn;
};

UCLASS()
class NETTEST_API ANetTestPlayerState : public APlayerState
{
	GENERATED_BODY()

public:

	UPROPERTY()
	FDisConnectedPlayerData DisConnectedPlayerData;

private:
	uint8 bReconnected:1;

public:

	virtual void OnDeactivated() override;

	bool IsReconnected() const
	{
		return bReconnected; 
	}

	virtual void OnReactivated() override;
};
