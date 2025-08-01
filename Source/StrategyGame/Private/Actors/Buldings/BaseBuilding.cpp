// Fill out your copyright notice in the Description page of Project Settings.


#include "Actors/Buldings/BaseBuilding.h"
#include "Components/StaticMeshComponent.h"
#include "Data/FBuildingData.h"
#include "Engine/DataTable.h"
#include "Widgets/BuildingIcon.h"
#include "Widgets/BuildingDescriptionWidget.h"
#include "Components/WidgetComponent.h"
#include <Kismet/KismetMathLibrary.h>
#include "Components/BoxComponent.h"
#include "InputActionValue.h"
#include "StrategyGameTypes.h"
#include "Actors/ResourceZones/ResourceZone.h"
#include "EnhancedInputComponent.h"


ABaseBuilding::ABaseBuilding()
{
    PrimaryActorTick.bCanEverTick = true;

    // Setup Mesh
    Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
    RootComponent = Mesh;
    Mesh->SetCollisionProfileName(UCollisionProfile::BlockAll_ProfileName); 

    // Setup OverlapBox
    OverlapBox = CreateDefaultSubobject<UBoxComponent>(TEXT("OverlapBox"));
    OverlapBox->SetupAttachment(Mesh);
    OverlapBox->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
    OverlapBox->SetCollisionObjectType(ECollisionChannel::ECC_WorldDynamic);
    OverlapBox->SetCollisionResponseToAllChannels(ECR_Ignore);
    OverlapBox->SetCollisionResponseToChannel(ECC_ResourceZone, ECR_Overlap);
    OverlapBox->SetCollisionResponseToChannel(ECC_Building, ECR_Overlap);
    OverlapBox->SetCollisionResponseToChannel(ECC_Camera, ECR_Block);
    OverlapBox->SetCollisionResponseToChannel(ECC_Visibility, ECR_Block);
    OverlapBox->SetGenerateOverlapEvents(true);

    // Setup Name Widget
    NameWidget = CreateDefaultSubobject<UWidgetComponent>(TEXT("InfoWidget"));
    NameWidget->SetupAttachment(Mesh);
    NameWidget->SetWidgetClass(MyWidgetClass);
    NameWidget->SetDrawAtDesiredSize(true);
    NameWidget->SetWidgetSpace(EWidgetSpace::Screen); 

    // Setup Description Widget
    DescriptionWidget = CreateDefaultSubobject<UWidgetComponent>(TEXT("DescriptionWidget"));
    DescriptionWidget->SetupAttachment(Mesh);
    DescriptionWidget->SetHiddenInGame(true);
    DescriptionWidget->SetWidgetClass(TSubclassOf<UBuildingDescriptionWidget>());
    DescriptionWidget->SetDrawAtDesiredSize(true);
    DescriptionWidget->SetWidgetSpace(EWidgetSpace::Screen);
}

void ABaseBuilding::BeginPlay()
{
    Super::BeginPlay();

    InitDataFromDataTable(); 


}

void ABaseBuilding::InitDataFromDataTable()
{
    if (BuildingDataTable)
    {
        const FString Context = TEXT("Building data context");
        FBuildingData* Row = BuildingDataTable->FindRow<FBuildingData>(RowName, Context);

        if (Row)
        {
            CachedData = *Row;

            // Set Mesh
            if (IsValid(Row->Mesh))
            {
                Mesh->SetStaticMesh(Row->Mesh);
            }
            else
            {
                UE_LOG(LogTemp, Error, TEXT("Mesh not found"));
            }

            // Set Material Instance
            if (IsValid(Row->Material))
            {
                Mesh->SetMaterial(0, Row->Material);
            }
            else
            {
                UE_LOG(LogTemp, Error, TEXT("Material not found"));
            }

            // Set building type
            BuildingType = Row->BuildingType;

            // Set resource type
            ResourceType = Row->ResourceType;

            // Set Building name in icon widget
            if (UBuildingIcon* BuildingIcon = Cast<UBuildingIcon>(NameWidget->GetUserWidgetObject()))
            {
                BuildingIcon->SetBuildingName(Row->BuildingName);
            }

            // Set Building Description in widget
            if (UBuildingDescriptionWidget* BuildingDescriptionWidget = Cast<UBuildingDescriptionWidget>(DescriptionWidget->GetUserWidgetObject()))
            {
                BuildingDescriptionWidget->SetBuildingDescription(Row->BuildingDescription);
            }


        }
        else
        {
            UE_LOG(LogTemp, Error, TEXT("ABaseBuilding: Row '%s' not found in DataTable"), *RowName.ToString());
        }
    }
}

void ABaseBuilding::CheckCanBuild()
{
    UE_LOG(LogTemp, Display, TEXT("Check Can Build"));

    FHitResult HitResult;
    GetWorld()->GetFirstPlayerController()->GetHitResultUnderCursor(ECC_Visibility, false, HitResult);

    if (HitResult.bBlockingHit)
    {
        FVector MouseWorldLocation = HitResult.Location;
        MouseWorldLocation.Z = 0.0f;

        float GridSize = 50.0f;
        FVector SnappedLocation = UKismetMathLibrary::Vector_SnappedToGrid(MouseWorldLocation, GridSize);
        SetActorLocation(SnappedLocation);

        ValidatePlacement(SnappedLocation);
    }
}

void ABaseBuilding::ValidatePlacement(const FVector& Location)
{
    FVector BoxExtent = FVector(100, 100, 100); // TODO Change
    FVector BoxCenter = Location;

    TArray<FOverlapResult> Overlaps;
    FCollisionQueryParams Params;
    Params.AddIgnoredActor(this);

    bool bOverlapping = GetWorld()->OverlapMultiByChannel(
        Overlaps,
        BoxCenter,
        FQuat::Identity,
        ECC_ResourceZone, // Custom channel
        FCollisionShape::MakeBox(BoxExtent),
        Params
    );

    bool bOverlapsAnotherBuilding = false;
    bool bOverlapsResourceZone = false;
    bool bValidResourceZone = false;

    AResourceZone* FoundZone = nullptr;

    for (const FOverlapResult& Result : Overlaps)
    {
        if (ABaseBuilding* OtherBuilding = Cast<ABaseBuilding>(Result.GetActor()))
        {
            bOverlapsAnotherBuilding = true;
        }

        if (AResourceZone* Zone = Cast<AResourceZone>(Result.GetActor()))
        {
            bOverlapsResourceZone = true;

            if (Zone->GetIsAvailable() && Zone->ResourceType == ResourceType)
            {
                bValidResourceZone = true;
                FoundZone = Zone;
            }
        }
    }

    // Main Logic 
    if (BuildingType == EBuildingType::House)
    {
        // Cant place on other buildings ResourceZone
        bIsValidPlacement = !bOverlapsAnotherBuilding && !bOverlapsResourceZone;
    }
    else // For resource 
    {
        // Can place only on needed res position and cant overlap with buildings
        bIsValidPlacement = bValidResourceZone && !bOverlapsAnotherBuilding;
        if (bIsValidPlacement)
        {
            CachedResourceZone = FoundZone;
        }
    }

    Mesh->SetMaterial(0, bIsValidPlacement ? GoodPositionOutlineMaterial : BadPositionOutlineMaterial);
}

void ABaseBuilding::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime); 
}

void ABaseBuilding::SwitchInfoWidgetVisibility(const bool& bIsVisible)
{
    DescriptionWidget->SetHiddenInGame(!bIsVisible);
}

void ABaseBuilding::SelectActor_Implementation(bool bIsVisible)
{
    SwitchInfoWidgetVisibility(bIsVisible);
}

void ABaseBuilding::BuildingModeEnabled()
{
    GetWorld()->GetTimerManager().SetTimer(BuildCheckTimerHandle, this, &ABaseBuilding::CheckCanBuild, 0.1f, true);
    //OnEnteredBuildingMode.Broadcast();
}

void ABaseBuilding::TryToBuild()
{
    if (!bIsValidPlacement)
    {
        CancelBuild("Invalid Placement");
        return;
    }

    if (CachedResourceZone)
    {
        CachedResourceZone->SetIsAvailable(false);
    }

    UE_LOG(LogTemp, Display, TEXT("Built"));
    GetWorld()->GetTimerManager().ClearTimer(BuildCheckTimerHandle);

    this->SetActorEnableCollision(true);

    if (Mesh && CachedData.Material)
    {
        Mesh->SetMaterial(0, CachedData.Material);
    }

    OnBuildFinished.Broadcast();
}

void ABaseBuilding::CancelBuild(const FString& Reason)
{
    UE_LOG(LogTemp, Warning, TEXT("Build error: %s"), *Reason);
    OnCancelBuild.Broadcast(Reason);
}





