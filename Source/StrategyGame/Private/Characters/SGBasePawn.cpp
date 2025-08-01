// Fill out your copyright notice in the Description page of Project Settings.


#include "Characters/SGBasePawn.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/SpringArmComponent.h"

#include "Camera/CameraComponent.h"
#include "InputActionValue.h"
#include "EnhancedInputComponent.h"
#include "GameFramework/FloatingPawnMovement.h"




ASGBasePawn::ASGBasePawn()
{

	PrimaryActorTick.bCanEverTick = true;

	CapsuleComponent = CreateDefaultSubobject<UCapsuleComponent>(TEXT("CapsuleComponent")); 
	RootComponent = CapsuleComponent; 

	SpringArm = CreateDefaultSubobject<USpringArmComponent>(TEXT("SpringArm"));
	SpringArm->SetupAttachment(RootComponent); 

	CameraComponent = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera")); 
	CameraComponent->SetupAttachment(SpringArm); 
	CameraComponent->SetActive(true);

	FloatingPawnMovement = CreateDefaultSubobject<UFloatingPawnMovement>(TEXT("FloatingMovementComponent")); 
}

void ASGBasePawn::BeginPlay()
{
	Super::BeginPlay();
	
}

void ASGBasePawn::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent); 

	if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent))
	{
		// Move to controller
		EnhancedInputComponent->BindAction(MoveInputAction, ETriggerEvent::Triggered, this, &ASGBasePawn::Move); 
	}


}

void ASGBasePawn::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void ASGBasePawn::Move(const FInputActionValue& Value)
{
	const FVector2D MovementInput = Value.Get<FVector2D>(); 
		
	if (IsValid(Controller))
	{
		AddMovementInput(GetActorForwardVector(), MovementInput.Y);
		AddMovementInput(GetActorRightVector(), MovementInput.X);
	}
}




