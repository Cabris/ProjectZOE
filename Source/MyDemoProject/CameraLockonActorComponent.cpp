// Fill out your copyright notice in the Description page of Project Settings.

#include "CameraLockonActorComponent.h"
#include "Kismet/GameplayStatics.h"
#include "EnemyPawn.h"
#include "Engine.h"


// Sets default values for this component's properties
UCameraLockonActorComponent::UCameraLockonActorComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}


// Called when the game starts
void UCameraLockonActorComponent::BeginPlay()
{
	Super::BeginPlay();
}

void UCameraLockonActorComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	if (!CameraRef)
	{
		return;
	}
	//UE_LOG(LogTemp, Warning, TEXT("UCameraLockonActorComponent::TickComponent EnableLockon: %d"), EnableLockon);

	if (EnableLockon)
	{
		AActor* TargetActor = FindLockonActor();

		if (TargetActor != CurrentLockonActor)
		{
			if (CurrentLockonActor && !LockoCurrentTarget)
			{
				OnActorUnLockon.Broadcast(CurrentLockonActor);
			}


			if (TargetActor && !LockoCurrentTarget || !CurrentLockonActor)
			{
				OnActorLockon.Broadcast(TargetActor);
				CurrentLockonActor = TargetActor;
			}
		}
	}
	else
	{
		if (CurrentLockonActor)
		{
			OnActorUnLockon.Broadcast(CurrentLockonActor);
			CurrentLockonActor = nullptr;
		}
	}
}

AActor* UCameraLockonActorComponent::FindLockonActor()
{
	FVector CameraForward = CameraRef->GetForwardVector();
	FVector CameraLocation = CameraRef->GetComponentLocation();
	AActor* BestActor = nullptr;
	AActor* NearestActor = nullptr;
	float MinAngle = FMath::DegreesToRadians(LockonAngle);
	float MinDistance = LockonDistance;


	for (TActorIterator<AActor> It(GetWorld()); It; ++It)
	{
		AActor* Pawn = *It;

		if (!Pawn->IsA(ATargetActorClass)) {
			continue;
		}

		FVector PawnLocation = Pawn->GetActorLocation();
		FVector ToPawn = (PawnLocation - CameraLocation).GetSafeNormal();

		// 計算攝影機視角與物件方向的夾角
		float DotProduct = FVector::DotProduct(CameraForward, ToPawn);
		float Angle = FMath::Acos(DotProduct);  // 夾角（弧度）
		if (Angle < MinAngle) {
			MinAngle = Angle;
			BestActor = Pawn;
		}

		// 計算與攝影機位置的距離
		float Distance = FVector::Dist(CameraLocation, PawnLocation);
		if (Distance < MinDistance) {
			MinDistance = Distance;
			NearestActor = Pawn;
		}

	}
	AActor* TargetActor = BestActor ? BestActor : NearestActor;

	if (TargetActor)
	{
		//UE_LOG(LogTemp, Warning, TEXT("Selected Actor: %s"), *TargetActor->GetName());
	}
	return TargetActor;
}




