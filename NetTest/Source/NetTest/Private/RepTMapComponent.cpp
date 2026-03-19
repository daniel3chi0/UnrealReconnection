// Fill out your copyright notice in the Description page of Project Settings.


#include "RepTMapComponent.h"

#include "Net/UnrealNetwork.h"
#include "Net/Core/PushModel/PushModel.h"

// Sets default values for this component's properties
URepTMapComponent::URepTMapComponent()
{
	SetIsReplicatedByDefault(true);
}


// Called when the game starts
void URepTMapComponent::BeginPlay()
{
	Super::BeginPlay();

	// ...
	
}

void URepTMapComponent::OnRep_RepArrayChange()
{
	ToRepMap.Reset();
	for(const FRepArrayStruct& RepArrayElement : OnRepArray)
	{
		ToRepMap.Emplace(RepArrayElement.Key, RepArrayElement.Value);
	}
}


void URepTMapComponent::UpdateMapToArrayValue()
{
	OnRepArray.Reset();
	const TArray<TPair<FString, ACharacter*>>& PairArray = ToRepMap.Array();
	for(const TPair<FString, ACharacter*>& Pair : PairArray)
	{
		FRepArrayStruct RepArrayElement;
		RepArrayElement.Key = Pair.Key;
		RepArrayElement.Value = Pair.Value;
		OnRepArray.Add(MoveTemp(RepArrayElement));
	}
}

void URepTMapComponent::Server_ToRepMap_Empty_Implementation()
{
	ToRepMap.Empty();
	UpdateMapToArrayValue();
	MARK_PROPERTY_DIRTY_FROM_NAME(URepTMapComponent, OnRepArray, this);
}

void URepTMapComponent::Server_ToRepMap_Remove_Implementation(const FString& Key)
{
	ToRepMap.Remove(Key);
	UpdateMapToArrayValue();
	MARK_PROPERTY_DIRTY_FROM_NAME(URepTMapComponent, OnRepArray, this);
}

void URepTMapComponent::Server_ToRepMap_Emplace_Implementation(const FString& Key, ACharacter* Value)
{
	ToRepMap.Emplace(Key,Value);
	UpdateMapToArrayValue();
	MARK_PROPERTY_DIRTY_FROM_NAME(URepTMapComponent, OnRepArray, this);
}

void URepTMapComponent::GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	FDoRepLifetimeParams SharedParams;
	SharedParams.bIsPushBased = true;
	
	DOREPLIFETIME_WITH_PARAMS_FAST(URepTMapComponent, OnRepArray, SharedParams);
	//DOREPLIFETIME(URepTMapComponent, OnRepArray);
}

