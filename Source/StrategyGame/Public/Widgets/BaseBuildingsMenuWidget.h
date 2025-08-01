// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"

#include "BaseBuildingsMenuWidget.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnBuildingSelected, FString, RowName);

UCLASS()
class STRATEGYGAME_API UBaseBuildingsMenuWidget : public UUserWidget
{
	GENERATED_BODY()
	
public: 

	UPROPERTY(BlueprintAssignable, Category = "Building")
	FOnBuildingSelected OnBuildingSelected;

};
