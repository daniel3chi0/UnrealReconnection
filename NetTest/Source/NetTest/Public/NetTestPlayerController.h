// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "NetTestPlayerController.generated.h"

/**
 * 
 */
UCLASS()
class NETTEST_API ANetTestPlayerController : public APlayerController
{
	GENERATED_BODY()

public:
	//virtual void PawnLeavingGame() override;

	virtual void Destroyed() override;

	virtual void CleanupPlayerState() override;
};
