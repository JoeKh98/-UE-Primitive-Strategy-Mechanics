// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#define ECC_ResourceZone ECC_GameTraceChannel1
#define ECC_Building ECC_GameTraceChannel2

UENUM(BlueprintType)
enum class EBuildingType : uint8
{
    None UMETA(DisplayName = "None"),
    Mine UMETA(DisplayName = "Mine"),
    Lumbermill UMETA(DisplayName = "Lumbermill"),
    Farm UMETA(DisplayName = "Farm"),
    House UMETA(DisplayName = "House")
};

UENUM(BlueprintType)
enum class EResourceType : uint8
{
    None UMETA(DisplayName = "None"),
    Mine UMETA(DisplayName = "Mine"),
    Wood UMETA(DisplayName = "Wood"),
    Meat UMETA(DisplayName = "Meat"),
    People UMETA(DisplayName = "People")
};
