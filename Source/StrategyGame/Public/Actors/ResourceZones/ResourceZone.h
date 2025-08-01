// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ResourceZone.generated.h"

class UBoxComponent; 
enum class EResourceType : uint8; 


UCLASS()
class STRATEGYGAME_API AResourceZone : public AActor
{
	GENERATED_BODY()
	
public:

    AResourceZone();

    bool GetIsAvailable() const;
    void SetIsAvailable(bool In_bIsAvailable);

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Resource")
    EResourceType ResourceType;

    UPROPERTY(EditDefaultsOnly)
    UBoxComponent* ZoneBox;

    UPROPERTY(EditDefaultsOnly)
    UMeshComponent* Mesh; 

protected:

    virtual void BeginPlay() override; 

private:

    bool bIsAvailable; 

};
