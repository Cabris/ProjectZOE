// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/Actor.h"
#include "CameraPawnDetectorComponent.generated.h"


DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnActorsEnteredView, TArray<AActor*>, DetectedActors);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnActorsExixtedView, TArray <AActor*>, DetectedActors);

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class MYDEMOPROJECT_API UCameraPawnDetectorComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UCameraPawnDetectorComponent();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "DefaultValues")
	UCameraComponent* CameraRef;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "DefaultValues")
	TArray<APawn*> VisiblePawns;  //目前畫面內的Pawn

	UPROPERTY(EditAnywhere, Category = "DefaultValues")
	TSubclassOf<AActor> AEnemyPawnClass;
	UPROPERTY(EditAnywhere, Category = "DefaultValues")
	int32 MaxPawnPerCheck = 5;//每次檢查最多檢查幾個Pawn
	UPROPERTY(EditAnywhere, Category = "DefaultValues")
	float CheckRate = 10;//每秒檢查次數
	UPROPERTY(EditAnywhere, BlueprintReadWrite,Category = "DefaultValues")
	bool DoCheckVisiblePawns=false;
	UFUNCTION(BlueprintCallable)
	void ClearVisiblePawns();

	UPROPERTY(BlueprintAssignable, Category = "Events")
	FOnActorsEnteredView OnActorsEnteredView;
	UPROPERTY(BlueprintAssignable, Category = "Events")
	FOnActorsExixtedView OnActorsExixtedView;

protected:
	// Called when the game starts
	virtual void BeginPlay() override;
	void CheckVisiblePawns(float DeltaTime);
public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;
private:
	float CheckRateCounter = 0;//檢查計時器
};
