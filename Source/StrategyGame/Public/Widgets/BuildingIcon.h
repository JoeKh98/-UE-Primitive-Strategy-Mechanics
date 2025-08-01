// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "BuildingIcon.generated.h"

class UTextBlock;

UCLASS()
class STRATEGYGAME_API UBuildingIcon : public UUserWidget
{
	GENERATED_BODY()



public: 

	// Setting name of the building
	void SetBuildingName(const FText& NewName);


protected:
	
	UPROPERTY(meta = (BindWidget))
	UTextBlock* Name_TextBlock;

	
};
