// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "SGBaseController.generated.h"

class UInputMappingContext;
class UInputAction;
struct FInputActionValue; 

class ABaseBuilding;

class UBaseBuildingsMenuWidget; 

UCLASS()
class STRATEGYGAME_API ASGBaseController : public APlayerController
{
	GENERATED_BODY()

public: 

	ASGBaseController(); 

	virtual void SetPawn(APawn* InPawn) override;

	UFUNCTION(BlueprintCallable, Category = Buildings)
	void SwitchBuildingModeState(const FInputActionValue& Value);

	
	void Build(const FInputActionValue& Value);
	void CancelBuilding(const FInputActionValue& Value);

	UFUNCTION(BlueprintCallable)
	void SpawnBuilding(FString RowName);

	void TryToDestroyBuildingToBuild();

	// Show and Hide Widget funcs
	void ShowBuildingMenu();
	void HideBuildingMenu();


public: 

	// Build Mode widget
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "UI")
	TSubclassOf<UBaseBuildingsMenuWidget> BuildingSelectionWidgetClass;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Building")
	TSubclassOf<ABaseBuilding> BuildingClass; 

	// Wiget ref
	UPROPERTY()
	UUserWidget* BuildingSelectionWidget;

	UPROPERTY(EditDefaultsOnly, Category = PlayerInput, meta = (AllowPrivateAccess = "true"))
	UInputMappingContext* InputMappingContext; 

protected: 

	virtual void BeginPlay() override; 

	virtual void SetupInputComponent() override; 

private: 

	void QuitGame();
	void Select(const FInputActionValue& Value);

	UFUNCTION()
	void HandleBuildStarted(); 

	UFUNCTION()
	void HandleBuildFinished();

	UFUNCTION()
	void HandleBuildError(const FString& Error);

private:

	bool bIsInBuildingMode;

	UPROPERTY()
	TSoftObjectPtr<class ASGBasePawn> CachedBasePawn;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = PlayerInput, meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UInputAction> SelectInputAction; 

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Building, meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UInputAction> BuildInputAction;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Building, meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UInputAction> BuildingModeInputAction;

	UPROPERTY()
	ABaseBuilding* CachedBuildingToBuild; 

	UPROPERTY()
	AActor* CachedSelectedActor = nullptr; 
	
};
