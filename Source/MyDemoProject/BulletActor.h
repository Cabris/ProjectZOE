// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "BulletActor.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnBulletFinished, ABulletActor*, DetectedPawn);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnBulletStarted, ABulletActor*, DetectedPawn);

UCLASS()
class MYDEMOPROJECT_API ABulletActor : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ABulletActor();
	UFUNCTION(BlueprintCallable)
	virtual void Initialize();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "DefaultValues")
	FVector InitDirection;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "DefaultValues")
	float InitSpeed;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "DefaultValues")
	UCurveFloat* InitialSpeedCurve;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "DefaultValues")
	AActor* TrackingTarget;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "DefaultValues")
	float TrackingSpeed;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "DefaultValues")
	UCurveFloat* TrackingSpeedCurve;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "DefaultValues")
	float BulletLifetime;
	UPROPERTY(BlueprintAssignable, Category = "Events")
	FOnBulletFinished OnBulletFinished;

	UPROPERTY(BlueprintAssignable, Category = "Events")
	FOnBulletStarted OnBulletStarted;

	UFUNCTION(BlueprintCallable)
	void OnHit(AActor* actor);
	UPROPERTY(EditAnywhere,BlueprintReadWrite, Category = "DefaultValues")
	float Damage=1;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "DefaultValues")
	FVector CurrentVelocity;
private:

	float ElapsedTime;
protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

};
