// Fill out your copyright notice in the Description page of Project Settings.


#include "PlayerPawn.h"

// Sets default values
APlayerPawn::APlayerPawn()
{
 	// Set this pawn to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

void APlayerPawn::MoveForward(float value)
{
	//UE_LOG(LogTemp, Warning, TEXT("MoveForward value=%f"), value);
	FVector direction = CameraRef->GetForwardVector();

	if (MovementTarget) {
		direction = MovementTarget->GetActorLocation() - CollisionCharaRootRef->GetComponentLocation();
		direction.Normalize();
	}
	AddMovementInput(direction, value * MoveSpeed);
}

void APlayerPawn::StrafeRight(float value)
{
	//UE_LOG(LogTemp, Warning, TEXT("StrafeRight value=%f"), value);
	FVector direction = CameraRef->GetRightVector();
	if (MovementTarget) {
		FVector	toTargetDirection = MovementTarget->GetActorLocation() - CollisionCharaRootRef->GetComponentLocation();
		toTargetDirection.Normalize();
		FVector upVect = CameraRef->GetUpVector();
		direction = FVector::CrossProduct(upVect, toTargetDirection);
		direction.Normalize();
	}
	AddMovementInput(direction, value* MoveSpeed);
}

void APlayerPawn::StrafeUp(float value)
{
	//UE_LOG(LogTemp, Warning, TEXT("StrafeUp value=%f"), value);
	FVector direction = CameraRef->GetUpVector();
	AddMovementInput(direction, value* MoveSpeed);
}

void APlayerPawn::AdjustPitch(float value)
{
	if (FMath::IsNearlyZero(value)) return;

	FRotator CurrentRotation = SpringArmRef->GetComponentRotation();
	float pitch = CurrentRotation.Pitch + value * CameraRotationSpeed;
	pitch = FMath::Clamp(pitch, -30.0f, 30.0f);
	FRotator NewRotation = FRotator(pitch, CurrentRotation.Yaw, CurrentRotation.Roll);
	SpringArmRef->SetWorldRotation(NewRotation);
}

void APlayerPawn::AdjustYaw(float value)
{
	if (FMath::IsNearlyZero(value)) return;

	FRotator CurrentRotation = SpringArmRef->GetComponentRotation();
	FRotator NewRotation = CurrentRotation.Add(0.0f, value * CameraRotationSpeed, 0.0f);
	SpringArmRef->SetWorldRotation(NewRotation);
}

void APlayerPawn::SetDash(float value)
{
	//UE_LOG(LogTemp, Warning, TEXT("Called SetDash: value=%f"), value);
}

// Called when the game starts or when spawned
void APlayerPawn::BeginPlay()
{
	Super::BeginPlay();
}

// Called every frame
void APlayerPawn::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	if (CollisionCharaRootRef != nullptr )
	{
		//UE_LOG(LogTemp, Warning, TEXT("Tick: MovementDirection=%s"), *MovementDirection.ToCompactString());
		if (MovementDirection.Length() > 0&& !MovementTarget) {
			//targetDirection = CameraRef->GetForwardVector();
			//targetDirection = MovementDirection;
			FVector targetDirection = CameraRef->GetForwardVector();

			auto rotation = FMath::RInterpTo(CollisionCharaRootRef->GetComponentRotation(),
				targetDirection.Rotation(), DeltaTime, RotationSpeed);
			CollisionCharaRootRef->SetWorldRotation(rotation);
		}
		
		if (MovementTarget) {
			FVector	targetDirection = MovementTarget->GetActorLocation() - CollisionCharaRootRef->GetComponentLocation();
			targetDirection.Normalize();
			auto rotation = FMath::RInterpTo(CollisionCharaRootRef->GetComponentRotation(),
			targetDirection.Rotation(), DeltaTime, RotationSpeed);
			CollisionCharaRootRef->SetWorldRotation(rotation);
			SpringArmRef->SetWorldRotation(rotation);
		}
	}

}

// Called to bind functionality to input
void APlayerPawn::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

}

