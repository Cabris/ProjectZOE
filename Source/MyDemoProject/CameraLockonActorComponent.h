// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/Actor.h"
#include "CameraLockonActorComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnActorLockon, AActor*, DetectedPawn);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnActorUnLockon, AActor*, DetectedPawn);
UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class MYDEMOPROJECT_API UCameraLockonActorComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UCameraLockonActorComponent();
	UPROPERTY(EditAnywhere, BlueprintReadWrite,Category = "DefaultValues")
	AActor* CurrentLockonActor;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "DefaultValues")
	UCameraComponent* CameraRef;

	UPROPERTY(EditAnywhere, BlueprintReadWrite,Category = "DefaultValues")
	TSubclassOf<AActor> ATargetActorClass;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "DefaultValues")
	float LockonDistance = 2000;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "DefaultValues")
	float LockonAngle = 30;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "DefaultValues")
	bool EnableLockon = true;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "DefaultValues")
	bool LockoCurrentTarget = false;

	UPROPERTY(BlueprintAssignable, Category = "Events")
	FOnActorLockon OnActorLockon;
	UPROPERTY(BlueprintAssignable, Category = "Events")
	FOnActorUnLockon OnActorUnLockon;

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;
private:
	AActor* FindLockonActor();
};
