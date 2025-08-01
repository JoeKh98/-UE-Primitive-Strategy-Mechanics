// Fill out your copyright notice in the Description page of Project Settings.


#include "Actors/ResourceZones/ResourceZone.h"
#include "StrategyGameTypes.h"
#include "Components/MeshComponent.h"
#include "Components/BoxComponent.h"

AResourceZone::AResourceZone()
{
    PrimaryActorTick.bCanEverTick = false;

    Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
    RootComponent = Mesh; 

    ZoneBox = CreateDefaultSubobject<UBoxComponent>(TEXT("ZoneBox"));
    ZoneBox->SetupAttachment(RootComponent);
    ZoneBox->SetCollisionObjectType(ECC_ResourceZone); 

    ResourceType = EResourceType::None;
    bIsAvailable = true; 

}

bool AResourceZone::GetIsAvailable() const
{
    return bIsAvailable;
}

void AResourceZone::SetIsAvailable(bool In_bIsAvailable)
{
    bIsAvailable = In_bIsAvailable;
}

void AResourceZone::BeginPlay()
{
    Super::BeginPlay();

    
}





