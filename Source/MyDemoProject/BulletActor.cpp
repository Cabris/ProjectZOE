// Fill out your copyright notice in the Description page of Project Settings.


#include "BulletActor.h"

// Sets default values
ABulletActor::ABulletActor()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

void ABulletActor::OnHit(AActor* actor)
{
    SetActorHiddenInGame(true);
    SetActorTickEnabled(false);
    OnBulletFinished.Broadcast(this);
    //UE_LOG(LogTemp, Warning, TEXT("ABulletActor OnHit: %s"), *actor->GetName());
}

// Called when the game starts or when spawned
void ABulletActor::BeginPlay()
{
	Super::BeginPlay();	
}

// Called every frame
void ABulletActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

    if (ElapsedTime >= BulletLifetime)
    {
        SetActorHiddenInGame(true);
        SetActorTickEnabled(false);
        OnBulletFinished.Broadcast(this);

    }
    ElapsedTime += DeltaTime;


    if (!InitialSpeedCurve||!TrackingSpeedCurve|| !TrackingTarget || TrackingTarget->IsPendingKillPending()) {
        //UE_LOG(LogTemp, Warning, TEXT("ABulletActor::Tick: %s:%d"),*GetClass()->GetName(), Target);
        SetActorLocation(GetActorLocation() + CurrentVelocity * DeltaTime);
        return;
    }

	FVector direction0= InitDirection;
    FVector direction1= (TrackingTarget->GetActorLocation() - GetActorLocation()).GetSafeNormal();
    float initScale = InitialSpeedCurve->GetFloatValue(ElapsedTime / BulletLifetime);
    float trackingScale = TrackingSpeedCurve->GetFloatValue(ElapsedTime / BulletLifetime);
    CurrentVelocity = direction0 * initScale * InitSpeed + direction1 * trackingScale* TrackingSpeed;
    SetActorLocation(GetActorLocation() + CurrentVelocity * DeltaTime);
}

void ABulletActor::Initialize()
{
    ElapsedTime = 0.0f;
    SetActorHiddenInGame(false);
    SetActorTickEnabled(true);
    SetActorEnableCollision(true);
    OnBulletStarted.Broadcast(this);
}



