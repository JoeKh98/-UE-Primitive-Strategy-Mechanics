// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "BuildingDescriptionWidget.generated.h"

/**
 * 
 */
UCLASS()
class STRATEGYGAME_API UBuildingDescriptionWidget : public UUserWidget
{
	GENERATED_BODY()

public:

	// Setting name of the building
	void SetBuildingDescription(const FText& NewName);


protected:

	UPROPERTY(meta = (BindWidget))
	class UTextBlock* Desc_TextBlock;

};
