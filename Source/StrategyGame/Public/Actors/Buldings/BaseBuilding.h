// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Utils/SGSelectInterface.h"
#include "Engine/DataTable.h"
#include "Data/FBuildingData.h"
#include "BaseBuilding.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnEnteredBuildingMode);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnBuildFinished);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnCancelBuild, const FString&, ErrorMessage);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnUIOpened);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnUIClosed);


class UStaticMeshComponent;
class UWidgetComponent;
class UBoxComponent;
class UBuildingIcon;

struct FInputActionValue;
class UInputAction;

enum class EBuildingType : uint8;
enum class EResourceType : uint8;

UCLASS()
class STRATEGYGAME_API ABaseBuilding : public AActor, public ISGSelectInterface
{

	GENERATED_BODY()
public: 

    ABaseBuilding();


    // Mesh
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
    UStaticMeshComponent* Mesh;

    // Name Widget
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "UI")
    UWidgetComponent* NameWidget;

    // Name Widget
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "UI")
    UWidgetComponent* DescriptionWidget;

    UPROPERTY(EditDefaultsOnly, Category = "UI")
    TSubclassOf<UBuildingIcon> MyWidgetClass;

    UPROPERTY(EditDefaultsOnly, Category = "Material")
    UMaterialInstance* BadPositionOutlineMaterial;

    UPROPERTY(EditDefaultsOnly, Category = "Material")
    UMaterialInstance* GoodPositionOutlineMaterial;

    // Building type -> Take from DataTable
    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    EBuildingType BuildingType;

    // Resource type -> Take from DataTable
    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    EResourceType ResourceType;

    // Table with data
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Building")
    UDataTable* BuildingDataTable;

    // Name of riw where we take data
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Building", meta = (ExposeOnSpawn = true))
    FName RowName;

    // Cached data (Mistake in type name)
    UPROPERTY(BlueprintReadOnly)
    FBuildingData CachedData;

    
    UPROPERTY(BlueprintAssignable, Category = "Building|Events")
    FOnEnteredBuildingMode OnEnteredBuildingMode;

    UPROPERTY(BlueprintAssignable, Category = "Building|Events")
    FOnBuildFinished OnBuildFinished;

    UPROPERTY(BlueprintAssignable, Category = "Building|Events")
    FOnCancelBuild OnCancelBuild;

    UPROPERTY(VisibleAnywhere)
    class UBoxComponent* OverlapBox;

    //UPROPERTY(BlueprintAssignable, Category = "Building|Events")
    //FOnUIOpened OnUIOpened;

    //UPROPERTY(BlueprintAssignable, Category = "Building|Events")
    //FOnUIClosed OnUIClosed;

protected: 
    virtual void BeginPlay() override; 

private: 

    void InitDataFromDataTable(); 
    void CheckCanBuild();
    void ValidatePlacement(const FVector& Location);


public: 

    virtual void Tick(float DeltaTime);

    // Show/Unshow description widget 
    UFUNCTION(BlueprintCallable)
    void SwitchInfoWidgetVisibility(const bool& bIsVisible);

    // Select Interface implementation
    void SelectActor_Implementation(bool bIsVisible) override;


    void BuildingModeEnabled();
    void TryToBuild();
    void CancelBuild(const FString& Reason);




private: 

    UPROPERTY()
    FTimerHandle BuildCheckTimerHandle;

    UPROPERTY()
    class AResourceZone* CachedResourceZone = nullptr; 

    bool bIsValidPlacement = false;
};
