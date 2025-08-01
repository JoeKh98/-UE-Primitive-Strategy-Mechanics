// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataTable.h" 
#include "StrategyGameTypes.h"
#include "FBuildingData.generated.h"



USTRUCT(BlueprintType)
struct FBuildingData : public FTableRowBase
{
    GENERATED_BODY()

    // What building it is
    UPROPERTY(EditAnywhere, BlueprintReadOnly)
    EBuildingType BuildingType;

    // What resource gets
    UPROPERTY(EditAnywhere, BlueprintReadOnly)
    EResourceType ResourceType;

    UPROPERTY(EditAnywhere, BlueprintReadOnly)
    UStaticMesh* Mesh;

    UPROPERTY(EditAnywhere, BlueprintReadOnly)
    UMaterialInstance* Material;
    
    UPROPERTY(EditAnywhere, BlueprintReadOnly)
    FText BuildingName;

    UPROPERTY(EditAnywhere, BlueprintReadOnly)
    FText BuildingDescription;

    FBuildingData() : BuildingType(EBuildingType::None), ResourceType(EResourceType::None), Mesh(nullptr), Material(nullptr) {}
    



};