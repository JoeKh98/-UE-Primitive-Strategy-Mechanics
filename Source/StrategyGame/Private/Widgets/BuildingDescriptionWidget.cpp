// Fill out your copyright notice in the Description page of Project Settings.


#include "Widgets/BuildingDescriptionWidget.h"
#include "Components/TextBlock.h"

void UBuildingDescriptionWidget::SetBuildingDescription(const FText& NewName)
{
    if (Desc_TextBlock)
    {
        Desc_TextBlock->SetText(NewName);
    }

}
