// Fill out your copyright notice in the Description page of Project Settings.


#include "Widgets/BuildingIcon.h"
#include "Components/TextBlock.h"

void UBuildingIcon::SetBuildingName(const FText& NewName)
{
    if (Name_TextBlock)
    {
        Name_TextBlock->SetText(NewName);
    }
}
