// Fill out your copyright notice in the Description page of Project Settings.


#include "Controllers/SGBaseController.h"
#include "Characters/SGBasePawn.h"
#include "Utils/SGSelectInterface.h"
#include "InputMappingContext.h"
#include "InputActionValue.h"
#include "EnhancedInputSubsystems.h"
#include "EnhancedInputComponent.h"
#include <Kismet/KismetSystemLibrary.h>
#include "Actors/Buldings/BaseBuilding.h"
#include "Blueprint/UserWidget.h"
#include "Widgets/BaseBuildingsMenuWidget.h"
#include <Kismet/GameplayStatics.h>

ASGBaseController::ASGBaseController()
{
	SetShowMouseCursor(true);
	bEnableClickEvents = true;
	bEnableMouseOverEvents = true;

	bIsInBuildingMode = false;

	
}

void ASGBaseController::SetPawn(APawn* InPawn)
{
	Super::SetPawn(InPawn);

	CachedBasePawn = Cast<ASGBasePawn>(InPawn);

}


// Show or hide building UI
void ASGBaseController::SwitchBuildingModeState(const FInputActionValue& Value)
{
	UE_LOG(LogTemp, Display, TEXT("Building Mode Enabled"));


	if (bIsInBuildingMode)
	{
		HideBuildingMenu();
	}
	else
	{
		ShowBuildingMenu();
	}
	
}

// Placing building when press LMB
void ASGBaseController::Build(const FInputActionValue& Value)
{
	if (!bIsInBuildingMode || !IsValid(CachedBuildingToBuild))
	{
		return;
	}

	CachedBuildingToBuild->TryToBuild(); 
}

void ASGBaseController::CancelBuilding(const FInputActionValue& Value)
{
	UE_LOG(LogTemp, Display, TEXT("Cancel Building"));
}

void ASGBaseController::SpawnBuilding(FString RowName)
{
	FActorSpawnParameters Params;
	Params.Owner = this;

	TryToDestroyBuildingToBuild();

	//CachedBuildingToBuild = GetWorld()->SpawnActor<ABaseBuilding>(BuildingClass, FVector::ZeroVector, FRotator::ZeroRotator, Params);
	CachedBuildingToBuild = GetWorld()->SpawnActorDeferred<ABaseBuilding>(BuildingClass, FTransform::Identity);

	if (CachedBuildingToBuild)
	{
		CachedBuildingToBuild->RowName = FName(RowName); 
		UGameplayStatics::FinishSpawningActor(CachedBuildingToBuild, FTransform::Identity);

		CachedBuildingToBuild->OnEnteredBuildingMode.AddDynamic(this, &ASGBaseController::HandleBuildStarted);
		CachedBuildingToBuild->OnBuildFinished.AddDynamic(this, &ASGBaseController::HandleBuildFinished);
		CachedBuildingToBuild->OnCancelBuild.AddDynamic(this, &ASGBaseController::HandleBuildError);


		CachedBuildingToBuild->BuildingModeEnabled();
	}
}

void ASGBaseController::TryToDestroyBuildingToBuild()
{
	if (IsValid(CachedBuildingToBuild))
	{
		CachedBuildingToBuild->Destroy();
		CachedBuildingToBuild = nullptr;
	}
}

void ASGBaseController::ShowBuildingMenu() 
{
	if (!BuildingSelectionWidget && BuildingSelectionWidgetClass)
	{
		BuildingSelectionWidget = CreateWidget<UBaseBuildingsMenuWidget>(this, BuildingSelectionWidgetClass);
	}

	if (BuildingSelectionWidget && !BuildingSelectionWidget->IsInViewport())
	{
		BuildingSelectionWidget->AddToViewport();

		SetInputMode(FInputModeGameAndUI());
		bIsInBuildingMode = true;
	}
}

void ASGBaseController::HideBuildingMenu()
{
	if (BuildingSelectionWidget && BuildingSelectionWidget->IsInViewport())
	{
		TryToDestroyBuildingToBuild();

		BuildingSelectionWidget->RemoveFromParent();

		SetInputMode(FInputModeGameAndUI());
		bIsInBuildingMode = false;
	}
}

void ASGBaseController::BeginPlay()
{
	Super::BeginPlay(); 
}

void ASGBaseController::SetupInputComponent()
{
	Super::SetupInputComponent();

	if (!InputMappingContext)
	{
		return; 
	}

	UEnhancedInputLocalPlayerSubsystem* InputSubsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer()); 

	if (InputSubsystem)
	{
		InputSubsystem->AddMappingContext(InputMappingContext, 0); 
	}

	if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(InputComponent))
	{
		EnhancedInputComponent->BindAction(SelectInputAction, ETriggerEvent::Completed, this, &ASGBaseController::Select); 
		EnhancedInputComponent->BindAction(BuildingModeInputAction, ETriggerEvent::Completed, this, &ASGBaseController::SwitchBuildingModeState);
		EnhancedInputComponent->BindAction(BuildInputAction, ETriggerEvent::Completed, this, &ASGBaseController::Build);
	}
}

void ASGBaseController::QuitGame()
{
	// Should change
	UKismetSystemLibrary::QuitGame(this, this, EQuitPreference::Quit, true);
}

void ASGBaseController::Select(const FInputActionValue& Value)
{
	if (bIsInBuildingMode)
	{
		return; 
	}

	// Mouse click hit result
	FHitResult HitResult;
	GetHitResultUnderCursor(ECC_Camera, false, HitResult);

	// Deselect previous Actor
	if (IsValid(CachedSelectedActor) && CachedSelectedActor->GetClass()->ImplementsInterface(USGSelectInterface::StaticClass()))
	{
		// Hide Widget
		ISGSelectInterface::Execute_SelectActor(CachedSelectedActor, false);
		CachedSelectedActor = nullptr; 
	}
	
	// Assign new selected actor
	CachedSelectedActor = HitResult.GetActor();

	if (IsValid(CachedSelectedActor) && CachedSelectedActor->GetClass()->ImplementsInterface(USGSelectInterface::StaticClass()))
	{
		UE_LOG(LogTemp, Warning, TEXT("Clicked on: %s"), *CachedSelectedActor->GetName());

		// Show Widget
		ISGSelectInterface::Execute_SelectActor(CachedSelectedActor, true);
	}
}

void ASGBaseController::HandleBuildStarted()
{
	UE_LOG(LogTemp, Log, TEXT("Controller: Build started"));
}

void ASGBaseController::HandleBuildFinished()
{
	UE_LOG(LogTemp, Log, TEXT("Controller: Build finished"));
	CachedBuildingToBuild = nullptr;
}

void ASGBaseController::HandleBuildError(const FString& Error)
{
	UE_LOG(LogTemp, Error, TEXT("Controller: Build error: %s"), *Error);
	TryToDestroyBuildingToBuild();
}


