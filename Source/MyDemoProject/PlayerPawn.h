// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "GameFramework/SpringArmComponent.h"
#include "Camera/CameraComponent.h"
#include <Components/CapsuleComponent.h>
#include "IDamageable.h"
#include "PlayerPawn.generated.h"


UCLASS()
class MYDEMOPROJECT_API APlayerPawn : public APawn, public IIDamageable
{
	GENERATED_BODY()

public:
	// Sets default values for this pawn's properties
	APlayerPawn();
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "DefaultValues")
	UPrimitiveComponent* CollisionCharaRootRef;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "DefaultValues")
	UPrimitiveComponent* CollisionRootRef;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "DefaultValues")
	USpringArmComponent* SpringArmRef;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "DefaultValues")
	UCameraComponent* CameraRef;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "DefaultValues") 
	float ThrustForce;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "DefaultValues")
	FVector MovementDirection;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "DefaultValues")
	float RotationSpeed=5;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "DefaultValues")
	float MoveSpeed = 5;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "DefaultValues")
	float CameraRotationSpeed = 5;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "DefaultValues")
	AActor* MovementTarget;

	UFUNCTION(BlueprintCallable)
	void MoveForward(float value);

	UFUNCTION(BlueprintCallable)
	void StrafeRight(float value);

	UFUNCTION(BlueprintCallable)
	void StrafeUp(float value);


	UFUNCTION(BlueprintCallable)
	void AdjustPitch(float value);//¾î¶b¡X¡X­Á¥õ¡]pitch¡^¡A¤À¤W¥õ©M¤U­Á¡F
	UFUNCTION(BlueprintCallable)
	void AdjustYaw(float value);//««¶b¡X¡X°¾Â\¡]yaw¡^¡A¤À¥ªÂ\©M¥kÂ\¡C

	//UFUNCTION(BlueprintCallable)
	//void AdjustRoll(float value);//¤À°f®É°wÂ½¡]¥ªÂ½¡^©M¶¶®É°wÂ½¡]¥kÂ½¡^¡F

	UFUNCTION(BlueprintCallable)
	void SetDash(float value);

	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
};
