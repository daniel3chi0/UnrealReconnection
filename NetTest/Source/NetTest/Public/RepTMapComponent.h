// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "RepTMapComponent.generated.h"

USTRUCT()
struct FRepArrayStruct
{
	GENERATED_BODY()

	UPROPERTY()
	FString Key;

	UPROPERTY()
	ACharacter* Value;
};

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class NETTEST_API URepTMapComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	URepTMapComponent();

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TMap<FString, ACharacter*> ToRepMap;

	UPROPERTY(ReplicatedUsing="OnRep_RepArrayChange")
	TArray<FRepArrayStruct> OnRepArray;

public:

	UFUNCTION()
	void OnRep_RepArrayChange();

	void UpdateMapToArrayValue();
	
	UFUNCTION(BlueprintCallable, Server, Reliable)
	void Server_ToRepMap_Emplace(const FString& Key, ACharacter* Value);

	UFUNCTION(BlueprintCallable, Server, Reliable)
	void Server_ToRepMap_Remove(const FString& Key);
	
	UFUNCTION(BlueprintCallable, Server, Reliable)
	void Server_ToRepMap_Empty();
};
